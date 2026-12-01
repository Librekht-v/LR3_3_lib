#pragma once

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

// класс динамического массива строк
class ArrayStructure {
public:
    ArrayStructure() = default;
    ArrayStructure(const ArrayStructure& other);
    ArrayStructure(ArrayStructure&& other) noexcept;
    ArrayStructure& operator=(const ArrayStructure& other);
    ArrayStructure& operator=(ArrayStructure&& other) noexcept;
    ~ArrayStructure();

    void pushBack(const string& value);
    void insert(size_t index, const string& value);
    string get(size_t index) const;
    string removeAt(size_t index);
    void set(size_t index, const string& value);
    size_t length() const;
    bool empty() const;
    void clear();
    vector<string> values() const;
    string toString() const;

    bool saveText(const string& filename) const;
    bool loadText(const string& filename);
    bool saveBinary(const string& filename) const;
    bool loadBinary(const string& filename);

private:
    void reserve(size_t requiredCapacity);

    string* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
};
