#include <catch2/catch_test_macros.hpp>

#include "ArrayStructure.hpp"
#include "CompleteBinaryTree.hpp"
#include "DoubleHashingHashTable.hpp"
#include "DoublyLinkedList.hpp"
#include "LinearProbingHashTable.hpp"
#include "QueueStructure.hpp"
#include "SinglyLinkedList.hpp"
#include "StackStructure.hpp"

#include <stdexcept>
#include <string>

using namespace std;

TEST_CASE("ArrayStructure operations and serialization", "[array]") {
    ArrayStructure arr;
    REQUIRE(arr.empty());
    arr.pushBack("alpha");
    arr.pushBack("gamma");
    arr.insert(1, "beta");
    REQUIRE(arr.length() == 3);
    REQUIRE(arr.get(1) == "beta");
    arr.set(1, "BETA");
    REQUIRE(arr.removeAt(0) == "alpha");
    REQUIRE(arr.toString() == "[BETA, gamma]");
    REQUIRE_THROWS_AS(arr.get(5), out_of_range);

    REQUIRE(arr.saveText("catch_arr.txt"));
    ArrayStructure arrText;
    REQUIRE(arrText.loadText("catch_arr.txt"));
    REQUIRE(arrText.toString() == "[BETA, gamma]");

    REQUIRE(arr.saveBinary("catch_arr.bin"));
    ArrayStructure arrBin;
    REQUIRE(arrBin.loadBinary("catch_arr.bin"));
    REQUIRE(arrBin.toString() == "[BETA, gamma]");
}

TEST_CASE("SinglyLinkedList and DoublyLinkedList operations", "[lists]") {
    SinglyLinkedList sl;
    sl.pushHead("a");
    sl.pushTail("c");
    sl.insertBefore("c", "b");
    sl.insertAfter("c", "d");
    REQUIRE(sl.find("b") == 1);
    REQUIRE(sl.removeBefore("c") == "b");
    REQUIRE(sl.removeAfter("c") == "d");
    REQUIRE(sl.removeValue("a"));
    REQUIRE(sl.removeTail() == "c");
    REQUIRE(sl.empty());

    sl.pushTail("x");
    sl.pushTail("y");
    REQUIRE(sl.saveText("catch_sl.txt"));
    REQUIRE(sl.saveBinary("catch_sl.bin"));
    SinglyLinkedList sl2;
    REQUIRE(sl2.loadText("catch_sl.txt"));
    REQUIRE(sl2.loadBinary("catch_sl.bin"));
    REQUIRE(sl2.toString() == "[x, y]");

    DoublyLinkedList dl;
    dl.pushHead("1");
    dl.pushTail("3");
    dl.insertBefore("3", "2");
    dl.insertAfter("3", "4");
    REQUIRE(dl.find("3") == 2);
    REQUIRE(dl.valuesReverse().front() == "4");
    REQUIRE(dl.removeBefore("3") == "2");
    REQUIRE(dl.removeAfter("3") == "4");
    REQUIRE(dl.removeHead() == "1");
    REQUIRE(dl.removeTail() == "3");
    REQUIRE(dl.empty());

    dl.pushTail("m");
    dl.pushTail("n");
    REQUIRE(dl.saveText("catch_dl.txt"));
    REQUIRE(dl.saveBinary("catch_dl.bin"));
    DoublyLinkedList dl2;
    REQUIRE(dl2.loadText("catch_dl.txt"));
    REQUIRE(dl2.loadBinary("catch_dl.bin"));
    REQUIRE(dl2.toString() == "[m, n]");
}

TEST_CASE("Stack, Queue and CompleteBinaryTree operations", "[linear_tree]") {
    StackStructure st;
    st.push("10");
    st.push("20");
    REQUIRE(st.top() == "20");
    REQUIRE(st.saveText("catch_st.txt"));
    REQUIRE(st.saveBinary("catch_st.bin"));
    REQUIRE(st.pop() == "20");
    StackStructure st2;
    REQUIRE(st2.loadText("catch_st.txt"));
    REQUIRE(st2.loadBinary("catch_st.bin"));
    REQUIRE(st2.length() == 2);

    QueueStructure q;
    q.push("10");
    q.push("20");
    REQUIRE(q.front() == "10");
    REQUIRE(q.saveText("catch_q.txt"));
    REQUIRE(q.saveBinary("catch_q.bin"));
    REQUIRE(q.pop() == "10");
    QueueStructure q2;
    REQUIRE(q2.loadText("catch_q.txt"));
    REQUIRE(q2.loadBinary("catch_q.bin"));
    REQUIRE(q2.length() == 2);

    CompleteBinaryTree tree;
    for (int i = 1; i <= 7; ++i) {
        tree.insert(to_string(i));
    }
    REQUIRE(tree.isComplete());
    REQUIRE(tree.find("6") == 5);
    REQUIRE(tree.saveText("catch_tree.txt"));
    REQUIRE(tree.saveBinary("catch_tree.bin"));
    CompleteBinaryTree tree2;
    REQUIRE(tree2.loadText("catch_tree.txt"));
    REQUIRE(tree2.loadBinary("catch_tree.bin"));
    REQUIRE(tree2.size() == 7);
}

TEST_CASE("HashTables operations and serialization", "[hash]") {
    LinearProbingHashTable lh(5);
    REQUIRE(lh.insert(10, "ten"));
    REQUIRE(lh.insert(15, "fifteen"));
    REQUIRE(lh.find(15).value() == "fifteen");
    REQUIRE(lh.remove(10));
    REQUIRE(lh.saveText("catch_lh.txt"));
    REQUIRE(lh.saveBinary("catch_lh.bin"));
    LinearProbingHashTable lh2;
    REQUIRE(lh2.loadText("catch_lh.txt"));
    REQUIRE(lh2.loadBinary("catch_lh.bin"));
    REQUIRE(lh2.find(15).value() == "fifteen");

    DoubleHashingHashTable dh(5);
    REQUIRE(dh.insert(3, "three"));
    REQUIRE(dh.insert(10, "ten"));
    REQUIRE(dh.find(10).value() == "ten");
    REQUIRE(dh.remove(3));
    REQUIRE(dh.saveText("catch_dh.txt"));
    REQUIRE(dh.saveBinary("catch_dh.bin"));
    DoubleHashingHashTable dh2;
    REQUIRE(dh2.loadText("catch_dh.txt"));
    REQUIRE(dh2.loadBinary("catch_dh.bin"));
    REQUIRE(dh2.find(10).value() == "ten");
}
