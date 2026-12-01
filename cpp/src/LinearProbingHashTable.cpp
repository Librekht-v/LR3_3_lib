#include "LinearProbingHashTable.hpp"
#include "SerializationUtils.hpp"

#include <sstream>

using namespace std;

LinearProbingHashTable::LinearProbingHashTable(size_t capacity)
    : cells_(capacity < 2 ? 2 : capacity) {}

size_t LinearProbingHashTable::positiveModulo(int key, size_t size) {
    const long long value = key;
    const long long result = value % static_cast<long long>(size);
    return static_cast<size_t>(result < 0 ? result + static_cast<long long>(size) : result);
}

bool LinearProbingHashTable::insert(int key, const string& value) {
    const size_t cap = cells_.size();
    const size_t start = positiveModulo(key, cap);
    optional<size_t> firstDeleted;

    for (size_t attempt = 0; attempt < cap; ++attempt) {
        const size_t index = (start + attempt) % cap;
        ++probes_;
        Entry& cell = cells_[index];
        if (cell.state == SlotState::Empty) {
            const size_t target = firstDeleted.value_or(index);
            cells_[target].state = SlotState::Occupied;
            cells_[target].key = key;
            cells_[target].value = value;
            ++size_;
            return true;
        }
        if (cell.state == SlotState::Deleted) {
            if (!firstDeleted.has_value()) {
                firstDeleted = index;
            }
        } else if (cell.key == key) {
            cell.value = value;
            return false;
        }
    }

    if (firstDeleted.has_value()) {
        const size_t target = *firstDeleted;
        cells_[target].state = SlotState::Occupied;
        cells_[target].key = key;
        cells_[target].value = value;
        ++size_;
        return true;
    }
    return false;
}

optional<string> LinearProbingHashTable::find(int key) const {
    const size_t cap = cells_.size();
    const size_t start = positiveModulo(key, cap);

    for (size_t attempt = 0; attempt < cap; ++attempt) {
        const size_t index = (start + attempt) % cap;
        ++probes_;
        const Entry& cell = cells_[index];
        if (cell.state == SlotState::Empty) {
            return nullopt;
        }
        if (cell.state == SlotState::Occupied && cell.key == key) {
            return cell.value;
        }
    }
    return nullopt;
}

bool LinearProbingHashTable::remove(int key) {
    const size_t cap = cells_.size();
    const size_t start = positiveModulo(key, cap);

    for (size_t attempt = 0; attempt < cap; ++attempt) {
        const size_t index = (start + attempt) % cap;
        ++probes_;
        Entry& cell = cells_[index];
        if (cell.state == SlotState::Empty) {
            return false;
        }
        if (cell.state == SlotState::Occupied && cell.key == key) {
            cell.state = SlotState::Deleted;
            cell.value.clear();
            --size_;
            return true;
        }
    }
    return false;
}

size_t LinearProbingHashTable::size() const {
    return size_;
}

size_t LinearProbingHashTable::capacity() const {
    return cells_.size();
}

bool LinearProbingHashTable::empty() const {
    return size_ == 0;
}

void LinearProbingHashTable::clear() {
    cells_.assign(cells_.size(), Entry{});
    size_ = 0;
    probes_ = 0;
}

size_t LinearProbingHashTable::probes() const {
    return probes_;
}

void LinearProbingHashTable::resetProbes() {
    probes_ = 0;
}

vector<pair<int, string>> LinearProbingHashTable::entries() const {
    vector<pair<int, string>> result;
    result.reserve(size_);
    for (const Entry& cell : cells_) {
        if (cell.state == SlotState::Occupied) {
            result.emplace_back(cell.key, cell.value);
        }
    }
    return result;
}

string LinearProbingHashTable::toString() const {
    ostringstream out;
    out << "{";
    bool first = true;
    for (const Entry& cell : cells_) {
        if (cell.state == SlotState::Occupied) {
            if (!first) {
                out << ", ";
            }
            out << cell.key << ": " << cell.value;
            first = false;
        }
    }
    out << "}";
    return out.str();
}

bool LinearProbingHashTable::saveText(const string& filename) const {
    return savePairsText(filename, cells_.size(), entries());
}

bool LinearProbingHashTable::loadText(const string& filename) {
    size_t cap = 0;
    vector<pair<int, string>> items;
    if (!loadPairsText(filename, cap, items)) {
        return false;
    }
    cells_.assign(cap, Entry{});
    size_ = 0;
    probes_ = 0;
    for (const auto& item : items) {
        insert(item.first, item.second);
    }
    return true;
}

bool LinearProbingHashTable::saveBinary(const string& filename) const {
    return savePairsBinary(filename, cells_.size(), entries());
}

bool LinearProbingHashTable::loadBinary(const string& filename) {
    size_t cap = 0;
    vector<pair<int, string>> items;
    if (!loadPairsBinary(filename, cap, items)) {
        return false;
    }
    cells_.assign(cap, Entry{});
    size_ = 0;
    probes_ = 0;
    for (const auto& item : items) {
        insert(item.first, item.second);
    }
    return true;
}
