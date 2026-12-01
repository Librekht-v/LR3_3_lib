#pragma once

#include "DoublyLinkedList.hpp"

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

// класс очереди на базе двусвязного списка
class QueueStructure {
public:
    void push(const string& value);
    string pop();
    const string& front() const;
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
    DoublyLinkedList list_;
};
