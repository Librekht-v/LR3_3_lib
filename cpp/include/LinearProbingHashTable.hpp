#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace std;

// класс хеш-таблицы с линейным пробированием
class LinearProbingHashTable {
public:
    explicit LinearProbingHashTable(size_t capacity = 29);

    bool insert(int key, const string& value);
    optional<string> find(int key) const;
    bool remove(int key);

    size_t size() const;
    size_t capacity() const;
    bool empty() const;
    void clear();
    size_t probes() const;
    void resetProbes();
    vector<pair<int, string>> entries() const;
    string toString() const;

    bool saveText(const string& filename) const;
    bool loadText(const string& filename);
    bool saveBinary(const string& filename) const;
    bool loadBinary(const string& filename);

private:
    enum class SlotState { Empty, Occupied, Deleted };

    // ячейка хеш-таблицы
    struct Entry {
        SlotState state = SlotState::Empty;
        int key = 0;
        string value;
    };

    static size_t positiveModulo(int key, size_t size);

    vector<Entry> cells_;
    size_t size_ = 0;
    mutable size_t probes_ = 0;
};
