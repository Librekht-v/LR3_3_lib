#pragma once

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

// класс односвязного списка строк
class SinglyLinkedList {
public:
    SinglyLinkedList() = default;
    SinglyLinkedList(const SinglyLinkedList& other);
    SinglyLinkedList(SinglyLinkedList&& other) noexcept;
    SinglyLinkedList& operator=(const SinglyLinkedList& other);
    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept;
    ~SinglyLinkedList();

    void pushHead(const string& value);
    void pushTail(const string& value);
    void insertBefore(const string& target, const string& value);
    void insertAfter(const string& target, const string& value);
    string removeHead();
    string removeTail();
    string removeBefore(const string& target);
    string removeAfter(const string& target);
    bool removeValue(const string& value);
    int find(const string& value) const;
    const string& headValue() const;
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
    // узел односвязного списка
    struct Node {
        explicit Node(string nodeValue) : value(std::move(nodeValue)) {}

        string value;
        Node* next = nullptr;
    };

    Node* head_ = nullptr;
    size_t size_ = 0;
};
