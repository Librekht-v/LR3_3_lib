#include "CompleteBinaryTree.hpp"
#include "SerializationUtils.hpp"

#include <queue>
#include <utility>

using namespace std;

unique_ptr<CompleteBinaryTree::Node> CompleteBinaryTree::clone(const Node* node) {
    if (!node) {
        return nullptr;
    }
    auto copy = make_unique<Node>(node->value);
    copy->left = clone(node->left.get());
    copy->right = clone(node->right.get());
    return copy;
}

CompleteBinaryTree::CompleteBinaryTree(const CompleteBinaryTree& other)
    : root_(clone(other.root_.get())), size_(other.size_) {}

CompleteBinaryTree& CompleteBinaryTree::operator=(const CompleteBinaryTree& other) {
    if (this != &other) {
        root_ = clone(other.root_.get());
        size_ = other.size_;
    }
    return *this;
}

void CompleteBinaryTree::insert(const string& value) {
    auto newNode = make_unique<Node>(value);
    if (!root_) {
        root_ = std::move(newNode);
        ++size_;
        return;
    }
    queue<Node*> q;
    q.push(root_.get());
    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        if (!current->left) {
            current->left = std::move(newNode);
            ++size_;
            return;
        }
        q.push(current->left.get());

        if (!current->right) {
            current->right = std::move(newNode);
            ++size_;
            return;
        }
        q.push(current->right.get());
    }
}

int CompleteBinaryTree::find(const string& value) const {
    if (!root_) {
        return -1;
    }
    queue<const Node*> q;
    q.push(root_.get());
    int index = 0;
    while (!q.empty()) {
        const Node* current = q.front();
        q.pop();

        if (current->value == value) {
            return index;
        }
        if (current->left) {
            q.push(current->left.get());
        }
        if (current->right) {
            q.push(current->right.get());
        }
        ++index;
    }
    return -1;
}

bool CompleteBinaryTree::isComplete() const {
    if (!root_) {
        return true;
    }
    queue<const Node*> q;
    q.push(root_.get());
    bool reachedEnd = false;

    while (!q.empty()) {
        const Node* current = q.front();
        q.pop();

        if (current->left) {
            if (reachedEnd) {
                return false;
            }
            q.push(current->left.get());
        } else {
            reachedEnd = true;
        }

        if (current->right) {
            if (reachedEnd) {
                return false;
            }
            q.push(current->right.get());
        } else {
            reachedEnd = true;
        }
    }
    return true;
}

size_t CompleteBinaryTree::size() const {
    return size_;
}

bool CompleteBinaryTree::empty() const {
    return size_ == 0;
}

void CompleteBinaryTree::clear() {
    root_.reset();
    size_ = 0;
}

vector<string> CompleteBinaryTree::values() const {
    vector<string> result;
    result.reserve(size_);
    if (!root_) {
        return result;
    }
    queue<const Node*> q;
    q.push(root_.get());
    while (!q.empty()) {
        const Node* current = q.front();
        q.pop();
        result.push_back(current->value);
        if (current->left) {
            q.push(current->left.get());
        }
        if (current->right) {
            q.push(current->right.get());
        }
    }
    return result;
}

string CompleteBinaryTree::toString() const {
    return joinValues(values());
}

bool CompleteBinaryTree::saveText(const string& filename) const {
    return saveStringsText(filename, values());
}

bool CompleteBinaryTree::loadText(const string& filename) {
    vector<string> items;
    if (!loadStringsText(filename, items)) {
        return false;
    }
    clear();
    for (const string& item : items) {
        insert(item);
    }
    return true;
}

bool CompleteBinaryTree::saveBinary(const string& filename) const {
    return saveStringsBinary(filename, values());
}

bool CompleteBinaryTree::loadBinary(const string& filename) {
    vector<string> items;
    if (!loadStringsBinary(filename, items)) {
        return false;
    }
    clear();
    for (const string& item : items) {
        insert(item);
    }
    return true;
}
