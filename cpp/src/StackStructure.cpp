#include "StackStructure.hpp"

#include <stdexcept>

using namespace std;

void StackStructure::push(const string& value) {
    list_.pushHead(value);
}

string StackStructure::pop() {
    if (list_.empty()) {
        throw runtime_error("стек пуст");
    }
    return list_.removeHead();
}

const string& StackStructure::top() const {
    if (list_.empty()) {
        throw runtime_error("стек пуст");
    }
    return list_.headValue();
}

size_t StackStructure::length() const {
    return list_.length();
}

bool StackStructure::empty() const {
    return list_.empty();
}

void StackStructure::clear() {
    list_.clear();
}

vector<string> StackStructure::values() const {
    return list_.values();
}

string StackStructure::toString() const {
    return list_.toString();
}

bool StackStructure::saveText(const string& filename) const {
    return list_.saveText(filename);
}

bool StackStructure::loadText(const string& filename) {
    return list_.loadText(filename);
}

bool StackStructure::saveBinary(const string& filename) const {
    return list_.saveBinary(filename);
}

bool StackStructure::loadBinary(const string& filename) {
    return list_.loadBinary(filename);
}
