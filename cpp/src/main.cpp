#include "ArrayStructure.hpp"
#include "CompleteBinaryTree.hpp"
#include "DoubleHashingHashTable.hpp"
#include "DoublyLinkedList.hpp"
#include "LinearProbingHashTable.hpp"
#include "QueueStructure.hpp"
#include "SinglyLinkedList.hpp"
#include "StackStructure.hpp"

#include <iostream>

using namespace std;

int main() {
    // демонстрация работы всех классов структур данных
    ArrayStructure arr;
    arr.pushBack("alpha");
    arr.pushBack("gamma");
    arr.insert(1, "beta");
    cout << "ArrayStructure: " << arr.toString() << "\n";

    SinglyLinkedList sList;
    sList.pushHead("first");
    sList.pushTail("third");
    sList.insertBefore("third", "second");
    cout << "SinglyLinkedList: " << sList.toString() << "\n";

    DoublyLinkedList dList;
    dList.pushTail("one");
    dList.pushTail("two");
    dList.pushHead("zero");
    cout << "DoublyLinkedList: " << dList.toString() << "\n";

    StackStructure stack;
    stack.push("10");
    stack.push("20");
    cout << "StackStructure: " << stack.toString() << " (top=" << stack.top() << ")\n";

    QueueStructure queue;
    queue.push("10");
    queue.push("20");
    cout << "QueueStructure: " << queue.toString() << " (front=" << queue.front() << ")\n";

    LinearProbingHashTable linHash(11);
    linHash.insert(1, "one");
    linHash.insert(12, "twelve");
    cout << "LinearProbingHashTable: " << linHash.toString() << "\n";

    DoubleHashingHashTable dblHash(11);
    dblHash.insert(5, "five");
    dblHash.insert(16, "sixteen");
    cout << "DoubleHashingHashTable: " << dblHash.toString() << "\n";

    CompleteBinaryTree tree;
    for (int i = 1; i <= 7; ++i) {
        tree.insert(to_string(i));
    }
    cout << "CompleteBinaryTree: " << tree.toString()
         << " (isComplete=" << (tree.isComplete() ? "true" : "false") << ")\n";

    // демонстрация текстовой и бинарной сериализации
    cout << "\n--- Сериализация и десериализация ---\n";
    arr.saveText("/tmp/lr3_arr.txt");
    ArrayStructure arrFromText;
    if (arrFromText.loadText("/tmp/lr3_arr.txt")) {
        cout << "Array text reload: " << arrFromText.toString() << "\n";
    }

    arr.saveBinary("/tmp/lr3_arr.bin");
    ArrayStructure arrFromBin;
    if (arrFromBin.loadBinary("/tmp/lr3_arr.bin")) {
        cout << "Array binary reload: " << arrFromBin.toString() << "\n";
    }

    dblHash.saveText("/tmp/lr3_hash.txt");
    DoubleHashingHashTable hashFromText;
    if (hashFromText.loadText("/tmp/lr3_hash.txt")) {
        cout << "DoubleHash text reload: " << hashFromText.toString() << "\n";
    }

    dblHash.saveBinary("/tmp/lr3_hash.bin");
    DoubleHashingHashTable hashFromBin;
    if (hashFromBin.loadBinary("/tmp/lr3_hash.bin")) {
        cout << "DoubleHash binary reload: " << hashFromBin.toString() << "\n";
    }

    return 0;
}
