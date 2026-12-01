#include "ArrayStructure.hpp"
#include "SerializationUtils.hpp"

#include <stdexcept>
#include <utility>

using namespace std;

// конструктор копирования
ArrayStructure::ArrayStructure(const ArrayStructure& other) {
    reserve(other.size_);
    for (size_t i = 0; i < other.size_; ++i) {
        data_[i] = other.data_[i];
    }
    size_ = other.size_;
}

// конструктор перемещения
ArrayStructure::ArrayStructure(ArrayStructure&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

// оператор присваивания копированием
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

// оператор присваивания перемещением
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

// деструктор освобождает выделенную память
ArrayStructure::~ArrayStructure() {
    delete[] data_;
}

// расширение буфера при нехватке места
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

vector<string> ArrayStructure::values() const {
    vector<string> result;
    result.reserve(size_);
    for (size_t i = 0; i < size_; ++i) {
        result.push_back(data_[i]);
    }
    return result;
}

string ArrayStructure::toString() const {
    return joinValues(values());
}

bool ArrayStructure::saveText(const string& filename) const {
    return saveStringsText(filename, values());
}

bool ArrayStructure::loadText(const string& filename) {
    vector<string> items;
    if (!loadStringsText(filename, items)) {
        return false;
    }
    clear();
    reserve(items.size());
    for (const string& item : items) {
        pushBack(item);
    }
    return true;
}

bool ArrayStructure::saveBinary(const string& filename) const {
    return saveStringsBinary(filename, values());
}

bool ArrayStructure::loadBinary(const string& filename) {
    vector<string> items;
    if (!loadStringsBinary(filename, items)) {
        return false;
    }
    clear();
    reserve(items.size());
    for (const string& item : items) {
        pushBack(item);
    }
    return true;
}
