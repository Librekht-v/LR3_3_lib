#pragma once

#include "SinglyLinkedList.hpp"

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

// класс стека на базе односвязного списка
class StackStructure {
public:
    void push(const string& value);
    string pop();
    const string& top() const;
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
    SinglyLinkedList list_;
};
