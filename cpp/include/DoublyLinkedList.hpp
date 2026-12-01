#pragma once

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

// класс двусвязного списка строк
class DoublyLinkedList {
public:
    DoublyLinkedList() = default;
    DoublyLinkedList(const DoublyLinkedList& other);
    DoublyLinkedList(DoublyLinkedList&& other) noexcept;
    DoublyLinkedList& operator=(const DoublyLinkedList& other);
    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept;
    ~DoublyLinkedList();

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
    vector<string> valuesReverse() const;
    string toString() const;

    bool saveText(const string& filename) const;
    bool loadText(const string& filename);
    bool saveBinary(const string& filename) const;
    bool loadBinary(const string& filename);

private:
    // узел двусвязного списка
    struct Node {
        explicit Node(string nodeValue) : value(std::move(nodeValue)) {}

        string value;
        Node* prev = nullptr;
        Node* next = nullptr;
    };

    Node* findNode(const string& value) const;
    string unlink(Node* node);

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    size_t size_ = 0;
};
