#include "DoublyLinkedList.hpp"
#include "SerializationUtils.hpp"

#include <stdexcept>
#include <utility>

using namespace std;

// конструктор копирования
DoublyLinkedList::DoublyLinkedList(const DoublyLinkedList& other) {
    for (const string& item : other.values()) {
        pushTail(item);
    }
}

// конструктор перемещения
DoublyLinkedList::DoublyLinkedList(DoublyLinkedList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

// оператор присваивания копированием
DoublyLinkedList& DoublyLinkedList::operator=(const DoublyLinkedList& other) {
    if (this == &other) {
        return *this;
    }
    DoublyLinkedList copy(other);
    swap(head_, copy.head_);
    swap(tail_, copy.tail_);
    swap(size_, copy.size_);
    return *this;
}

// оператор присваивания перемещением
DoublyLinkedList& DoublyLinkedList::operator=(DoublyLinkedList&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    clear();
    head_ = other.head_;
    tail_ = other.tail_;
    size_ = other.size_;
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
    return *this;
}

// деструктор удаляет все узлы
DoublyLinkedList::~DoublyLinkedList() {
    clear();
}

void DoublyLinkedList::pushHead(const string& value) {
    Node* node = new Node(value);
    node->next = head_;
    if (head_) {
        head_->prev = node;
    } else {
        tail_ = node;
    }
    head_ = node;
    ++size_;
}

void DoublyLinkedList::pushTail(const string& value) {
    Node* node = new Node(value);
    node->prev = tail_;
    if (tail_) {
        tail_->next = node;
    } else {
        head_ = node;
    }
    tail_ = node;
    ++size_;
}

void DoublyLinkedList::insertBefore(const string& target, const string& value) {
    Node* targetNode = findNode(target);
    if (!targetNode) {
        throw runtime_error("целевое значение не найдено");
    }
    if (targetNode == head_) {
        pushHead(value);
        return;
    }
    Node* node = new Node(value);
    node->prev = targetNode->prev;
    node->next = targetNode;
    targetNode->prev->next = node;
    targetNode->prev = node;
    ++size_;
}

void DoublyLinkedList::insertAfter(const string& target, const string& value) {
    Node* targetNode = findNode(target);
    if (!targetNode) {
        throw runtime_error("целевое значение не найдено");
    }
    if (targetNode == tail_) {
        pushTail(value);
        return;
    }
    Node* node = new Node(value);
    node->prev = targetNode;
    node->next = targetNode->next;
    targetNode->next->prev = node;
    targetNode->next = node;
    ++size_;
}

string DoublyLinkedList::removeHead() {
    if (!head_) {
        throw runtime_error("список пуст");
    }
    return unlink(head_);
}

string DoublyLinkedList::removeTail() {
    if (!tail_) {
        throw runtime_error("список пуст");
    }
    return unlink(tail_);
}

string DoublyLinkedList::removeBefore(const string& target) {
    Node* targetNode = findNode(target);
    if (!targetNode) {
        throw runtime_error("целевое значение не найдено");
    }
    if (!targetNode->prev) {
        throw runtime_error("перед целевым значением нет элемента");
    }
    return unlink(targetNode->prev);
}

string DoublyLinkedList::removeAfter(const string& target) {
    Node* targetNode = findNode(target);
    if (!targetNode) {
        throw runtime_error("целевое значение не найдено");
    }
    if (!targetNode->next) {
        throw runtime_error("после целевого значения нет элемента");
    }
    return unlink(targetNode->next);
}

bool DoublyLinkedList::removeValue(const string& value) {
    Node* node = findNode(value);
    if (!node) {
        return false;
    }
    unlink(node);
    return true;
}

int DoublyLinkedList::find(const string& value) const {
    const Node* current = head_;
    int index = 0;
    while (current) {
        if (current->value == value) {
            return index;
        }
        current = current->next;
        ++index;
    }
    return -1;
}

const string& DoublyLinkedList::headValue() const {
    if (!head_) {
        throw runtime_error("список пуст");
    }
    return head_->value;
}

size_t DoublyLinkedList::length() const {
    return size_;
}

bool DoublyLinkedList::empty() const {
    return head_ == nullptr;
}

void DoublyLinkedList::clear() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
}

vector<string> DoublyLinkedList::values() const {
    vector<string> result;
    result.reserve(size_);
    const Node* current = head_;
    while (current) {
        result.push_back(current->value);
        current = current->next;
    }
    return result;
}

vector<string> DoublyLinkedList::valuesReverse() const {
    vector<string> result;
    result.reserve(size_);
    const Node* current = tail_;
    while (current) {
        result.push_back(current->value);
        current = current->prev;
    }
    return result;
}

string DoublyLinkedList::toString() const {
    return joinValues(values());
}

DoublyLinkedList::Node* DoublyLinkedList::findNode(const string& value) const {
    Node* current = head_;
    while (current) {
        if (current->value == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

string DoublyLinkedList::unlink(Node* node) {
    string removed = node->value;
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        head_ = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        tail_ = node->prev;
    }
    delete node;
    --size_;
    return removed;
}

bool DoublyLinkedList::saveText(const string& filename) const {
    return saveStringsText(filename, values());
}

bool DoublyLinkedList::loadText(const string& filename) {
    vector<string> items;
    if (!loadStringsText(filename, items)) {
        return false;
    }
    clear();
    for (const string& item : items) {
        pushTail(item);
    }
    return true;
}

bool DoublyLinkedList::saveBinary(const string& filename) const {
    return saveStringsBinary(filename, values());
}

bool DoublyLinkedList::loadBinary(const string& filename) {
    vector<string> items;
    if (!loadStringsBinary(filename, items)) {
        return false;
    }
    clear();
    for (const string& item : items) {
        pushTail(item);
    }
    return true;
}
