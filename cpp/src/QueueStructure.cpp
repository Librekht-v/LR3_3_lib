#include "QueueStructure.hpp"

#include <stdexcept>

using namespace std;

void QueueStructure::push(const string& value) {
    list_.pushTail(value);
}

string QueueStructure::pop() {
    if (list_.empty()) {
        throw runtime_error("очередь пуста");
    }
    return list_.removeHead();
}

const string& QueueStructure::front() const {
    if (list_.empty()) {
        throw runtime_error("очередь пуста");
    }
    return list_.headValue();
}

size_t QueueStructure::length() const {
    return list_.length();
}

bool QueueStructure::empty() const {
    return list_.empty();
}

void QueueStructure::clear() {
    list_.clear();
}

vector<string> QueueStructure::values() const {
    return list_.values();
}

string QueueStructure::toString() const {
    return list_.toString();
}

bool QueueStructure::saveText(const string& filename) const {
    return list_.saveText(filename);
}

bool QueueStructure::loadText(const string& filename) {
    return list_.loadText(filename);
}

bool QueueStructure::saveBinary(const string& filename) const {
    return list_.saveBinary(filename);
}

bool QueueStructure::loadBinary(const string& filename) {
    return list_.loadBinary(filename);
}
