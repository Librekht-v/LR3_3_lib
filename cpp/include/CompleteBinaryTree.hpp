#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// класс полного бинарного дерева (вариант из лр1)
class CompleteBinaryTree {
public:
    CompleteBinaryTree() = default;
    CompleteBinaryTree(const CompleteBinaryTree& other);
    CompleteBinaryTree(CompleteBinaryTree&& other) noexcept = default;
    CompleteBinaryTree& operator=(const CompleteBinaryTree& other);
    CompleteBinaryTree& operator=(CompleteBinaryTree&& other) noexcept = default;
    ~CompleteBinaryTree() = default;

    void insert(const string& value);
    int find(const string& value) const;
    bool isComplete() const;
    size_t size() const;
    bool empty() const;
    void clear();
    vector<string> values() const;
    string toString() const;

    bool saveText(const string& filename) const;
    bool loadText(const string& filename);
    bool saveBinary(const string& filename) const;
    bool loadBinary(const string& filename);

private:
    // узел бинарного дерева
    struct Node {
        explicit Node(string val) : value(std::move(val)) {}

        string value;
        unique_ptr<Node> left;
        unique_ptr<Node> right;
    };

    static unique_ptr<Node> clone(const Node* node);

    unique_ptr<Node> root_;
    size_t size_ = 0;
};
