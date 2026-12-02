#include "ArrayStructure.hpp"
#include "SerializationUtils.hpp"

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

using namespace std;

namespace {
const uint64_t kMaxArraySize = 10000000ULL;
}

//КП
ArrayStructure::ArrayStructure(const ArrayStructure& other) {
    reserve(other.size_);
    for (size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
    size_ = other.size_;
}

//КПЕР
ArrayStructure::ArrayStructure(ArrayStructure&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

//ОПК
ArrayStructure& ArrayStructure::operator=(const ArrayStructure& other) {
    if (this == &other) {
        return *this;
    }
    ArrayStructure copy(other);
    swap(data_, copy.data_);
    swap(size_, copy.size_);
    swap(capacity_, copy.capacity_);
    return *this;
}

//ОПП
ArrayStructure& ArrayStructure::operator=(ArrayStructure&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    return *this;
}

//деструктор
ArrayStructure::~ArrayStructure() {
    delete[] data_;
}

//расширение буфера
void ArrayStructure::reserve(size_t requiredCapacity) {
    if (requiredCapacity <= capacity_) {
        return;
    }
    size_t newCapacity = capacity_ == 0 ? 4 : capacity_;
    while (newCapacity < requiredCapacity) {
        newCapacity *= 2;
    }
    string* newData = new string[newCapacity];
    for (size_t i = 0; i < size_; ++i) {
        newData[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = newData;
    capacity_ = newCapacity;
}

void ArrayStructure::pushBack(const string& value) {
    reserve(size_ + 1);
    data_[size_++] = value;
}

void ArrayStructure::insert(size_t index, const string& value) {
    if (index > size_) {
        throw out_of_range("индекс массива вне диапазона");
    }
    reserve(size_ + 1);
    for (size_t i = size_; i > index; --i) {
        data_[i] = std::move(data_[i - 1]);
    }
    data_[index] = value;
    ++size_;
}

string ArrayStructure::get(size_t index) const {
    if (index >= size_) {
        throw out_of_range("индекс массива вне диапазона");
    }
    return data_[index];
}

string ArrayStructure::removeAt(size_t index) {
    if (index >= size_) {
        throw out_of_range("индекс массива вне диапазона");
    }
    string removed = data_[index];
    for (size_t i = index; i + 1 < size_; ++i) {
        data_[i] = std::move(data_[i + 1]);
    }
    --size_;
    data_[size_].clear();
    return removed;
}

void ArrayStructure::set(size_t index, const string& value) {
    if (index >= size_) {
        throw out_of_range("индекс массива вне диапазона");
    }
    data_[index] = value;
}

size_t ArrayStructure::length() const {
    return size_;
}

bool ArrayStructure::empty() const {
    return size_ == 0;
}

void ArrayStructure::clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

string ArrayStructure::toString() const {
    ostringstream output;
    output << "[";
    for (size_t i = 0; i < size_; ++i) {
        if (i != 0) {
            output << ", ";
        }
        output << data_[i];
    }
    output << "]";
    return output.str();
}

bool ArrayStructure::saveText(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }
    out << size_ << "\n";
    for (size_t i = 0; i < size_; ++i) {
        out << escapeLine(data_[i]) << "\n";
    }
    return out.good();
}

bool ArrayStructure::loadText(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }
    string header;
    if (!getline(in, header)) {
        return false;
    }
    size_t count = 0;
    try {
        size_t pos = 0;
        unsigned long long parsed = stoull(header, &pos);
        if (pos != header.size() || parsed > kMaxArraySize) {
            return false;
        }
        count = static_cast<size_t>(parsed);
    } catch (...) {
        return false;
    }

    ArrayStructure loaded;
    loaded.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        string line;
        if (!getline(in, line)) {
            return false;
        }
        loaded.pushBack(unescapeLine(line));
    }
    *this = std::move(loaded);
    return true;
}

bool ArrayStructure::saveBinary(const string& filename) const {
    ofstream out(filename, ios::binary);
    if (!out.is_open()) {
        return false;
    }
    uint64_t count = static_cast<uint64_t>(size_);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (!out.good()) {
        return false;
    }
    bool ok = all_of(data_, data_ + size_, [&out](const string& item) {
        return writeBinaryString(out, item);
    });
    return ok && out.good();
}

bool ArrayStructure::loadBinary(const string& filename) {
    ifstream in(filename, ios::binary);
    if (!in.is_open()) {
        return false;
    }
    uint64_t count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in.good() || count > kMaxArraySize) {
        return false;
    }

    ArrayStructure loaded;
    loaded.reserve(static_cast<size_t>(count));
    for (uint64_t i = 0; i < count; ++i) {
        string value;
        if (!readBinaryString(in, value)) {
            return false;
        }
        loaded.pushBack(std::move(value));
    }
    *this = std::move(loaded);
    return true;
}
