#include "SinglyLinkedList.hpp"
#include "SerializationUtils.hpp"

#include <stdexcept>
#include <utility>

using namespace std;

// конструктор копирования
SinglyLinkedList::SinglyLinkedList(const SinglyLinkedList& other) {
    for (const string& item : other.values()) {
        pushTail(item);
    }
}

// конструктор перемещения
SinglyLinkedList::SinglyLinkedList(SinglyLinkedList&& other) noexcept
    : head_(other.head_), size_(other.size_) {
    other.head_ = nullptr;
    other.size_ = 0;
}

// оператор присваивания копированием
SinglyLinkedList& SinglyLinkedList::operator=(const SinglyLinkedList& other) {
    if (this == &other) {
        return *this;
    }
    SinglyLinkedList copy(other);
    swap(head_, copy.head_);
    swap(size_, copy.size_);
    return *this;
}

// оператор присваивания перемещением
SinglyLinkedList& SinglyLinkedList::operator=(SinglyLinkedList&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    clear();
    head_ = other.head_;
    size_ = other.size_;
    other.head_ = nullptr;
    other.size_ = 0;
    return *this;
}

// деструктор очищает все узлы
SinglyLinkedList::~SinglyLinkedList() {
    clear();
}

void SinglyLinkedList::pushHead(const string& value) {
    Node* node = new Node(value);
    node->next = head_;
    head_ = node;
    ++size_;
}

void SinglyLinkedList::pushTail(const string& value) {
    Node* node = new Node(value);
    if (!head_) {
        head_ = node;
        ++size_;
        return;
    }
    Node* current = head_;
    while (current->next) {
        current = current->next;
    }
    current->next = node;
    ++size_;
}

void SinglyLinkedList::insertBefore(const string& target, const string& value) {
    if (!head_) {
        throw runtime_error("список пуст");
    }
    if (head_->value == target) {
        pushHead(value);
        return;
    }
    Node* previous = head_;
    while (previous->next && previous->next->value != target) {
        previous = previous->next;
    }
    if (!previous->next) {
        throw runtime_error("целевое значение не найдено");
    }
    Node* node = new Node(value);
    node->next = previous->next;
    previous->next = node;
    ++size_;
}

void SinglyLinkedList::insertAfter(const string& target, const string& value) {
    Node* current = head_;
    while (current && current->value != target) {
        current = current->next;
    }
    if (!current) {
        throw runtime_error("целевое значение не найдено");
    }
    Node* node = new Node(value);
    node->next = current->next;
    current->next = node;
    ++size_;
}

string SinglyLinkedList::removeHead() {
    if (!head_) {
        throw runtime_error("список пуст");
    }
    Node* target = head_;
    string removed = target->value;
    head_ = head_->next;
    delete target;
    --size_;
    return removed;
}

string SinglyLinkedList::removeTail() {
    if (!head_) {
        throw runtime_error("список пуст");
    }
    if (!head_->next) {
        return removeHead();
    }
    Node* previous = head_;
    while (previous->next->next) {
        previous = previous->next;
    }
    string removed = previous->next->value;
    delete previous->next;
    previous->next = nullptr;
    --size_;
    return removed;
}

string SinglyLinkedList::removeBefore(const string& target) {
    if (!head_ || head_->value == target) {
        throw runtime_error("перед целевым значением нет элемента");
    }
    if (head_->next && head_->next->value == target) {
        return removeHead();
    }
    Node* beforePrevious = head_;
    while (beforePrevious->next && beforePrevious->next->next && beforePrevious->next->next->value != target) {
        beforePrevious = beforePrevious->next;
    }
    if (!beforePrevious->next || !beforePrevious->next->next) {
        throw runtime_error("целевое значение не найдено");
    }
    Node* removedNode = beforePrevious->next;
    string removed = removedNode->value;
    beforePrevious->next = removedNode->next;
    delete removedNode;
    --size_;
    return removed;
}

string SinglyLinkedList::removeAfter(const string& target) {
    Node* current = head_;
    while (current && current->value != target) {
        current = current->next;
    }
    if (!current) {
        throw runtime_error("целевое значение не найдено");
    }
    if (!current->next) {
        throw runtime_error("после целевого значения нет элемента");
    }
    Node* removedNode = current->next;
    string removed = removedNode->value;
    current->next = removedNode->next;
    delete removedNode;
    --size_;
    return removed;
}

bool SinglyLinkedList::removeValue(const string& value) {
    if (!head_) {
        return false;
    }
    if (head_->value == value) {
        removeHead();
        return true;
    }
    Node* previous = head_;
    while (previous->next && previous->next->value != value) {
        previous = previous->next;
    }
    if (!previous->next) {
        return false;
    }
    Node* target = previous->next;
    previous->next = target->next;
    delete target;
    --size_;
    return true;
}

int SinglyLinkedList::find(const string& value) const {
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

const string& SinglyLinkedList::headValue() const {
    if (!head_) {
        throw runtime_error("список пуст");
    }
    return head_->value;
}

size_t SinglyLinkedList::length() const {
    return size_;
}

bool SinglyLinkedList::empty() const {
    return head_ == nullptr;
}

void SinglyLinkedList::clear() {
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    size_ = 0;
}

vector<string> SinglyLinkedList::values() const {
    vector<string> result;
    result.reserve(size_);
    const Node* current = head_;
    while (current) {
        result.push_back(current->value);
        current = current->next;
    }
    return result;
}

string SinglyLinkedList::toString() const {
    return joinValues(values());
}

bool SinglyLinkedList::saveText(const string& filename) const {
    return saveStringsText(filename, values());
}

bool SinglyLinkedList::loadText(const string& filename) {
    vector<string> items;
    if (!loadStringsText(filename, items)) {
        return false;
    }
    clear();
    for (size_t i = items.size(); i > 0; --i) {
        pushHead(items[i - 1]);
    }
    return true;
}

bool SinglyLinkedList::saveBinary(const string& filename) const {
    return saveStringsBinary(filename, values());
}

bool SinglyLinkedList::loadBinary(const string& filename) {
    vector<string> items;
    if (!loadStringsBinary(filename, items)) {
        return false;
    }
    clear();
    for (size_t i = items.size(); i > 0; --i) {
        pushHead(items[i - 1]);
    }
    return true;
}
