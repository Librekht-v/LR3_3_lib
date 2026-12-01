#define BOOST_TEST_MODULE Lab3BoostTests
#include <boost/test/included/unit_test.hpp>

#include "ArrayStructure.hpp"
#include "CompleteBinaryTree.hpp"
#include "DoubleHashingHashTable.hpp"
#include "DoublyLinkedList.hpp"
#include "LinearProbingHashTable.hpp"
#include "QueueStructure.hpp"
#include "SinglyLinkedList.hpp"
#include "StackStructure.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

BOOST_AUTO_TEST_CASE(test_array_operations) {
    ArrayStructure arr;
    BOOST_CHECK(arr.empty());
    arr.pushBack("a");
    arr.pushBack("c");
    arr.insert(1, "b");
    BOOST_CHECK_EQUAL(arr.length(), 3u);
    BOOST_CHECK_EQUAL(arr.get(1), "b");
    arr.set(1, "B");
    BOOST_CHECK_EQUAL(arr.removeAt(0), "a");
    BOOST_CHECK_EQUAL(arr.toString(), "[B, c]");
    BOOST_CHECK_THROW(arr.get(10), out_of_range);
    BOOST_CHECK_THROW(arr.insert(10, "x"), out_of_range);
    BOOST_CHECK_THROW(arr.set(10, "x"), out_of_range);
    BOOST_CHECK_THROW(arr.removeAt(10), out_of_range);

    ArrayStructure copy(arr);
    ArrayStructure assigned;
    assigned = copy;
    ArrayStructure moved(std::move(copy));
    ArrayStructure moveAssigned;
    moveAssigned = std::move(moved);
    BOOST_CHECK_EQUAL(moveAssigned.toString(), "[B, c]");

    BOOST_CHECK(arr.saveText("boost_arr.txt"));
    ArrayStructure arrText;
    BOOST_CHECK(arrText.loadText("boost_arr.txt"));
    BOOST_CHECK_EQUAL(arrText.toString(), "[B, c]");

    BOOST_CHECK(arr.saveBinary("boost_arr.bin"));
    ArrayStructure arrBin;
    BOOST_CHECK(arrBin.loadBinary("boost_arr.bin"));
    BOOST_CHECK_EQUAL(arrBin.toString(), "[B, c]");
}

BOOST_AUTO_TEST_CASE(test_singly_and_doubly_lists) {
    SinglyLinkedList sl;
    BOOST_CHECK_THROW(sl.removeHead(), runtime_error);
    BOOST_CHECK_THROW(sl.removeTail(), runtime_error);
    BOOST_CHECK_THROW(sl.headValue(), runtime_error);
    sl.pushTail("b");
    sl.pushHead("a");
    sl.insertBefore("b", "ab");
    sl.insertAfter("b", "c");
    BOOST_CHECK_EQUAL(sl.find("b"), 2);
    BOOST_CHECK_EQUAL(sl.removeBefore("b"), "ab");
    BOOST_CHECK_EQUAL(sl.removeAfter("b"), "c");
    BOOST_CHECK(sl.removeValue("b"));
    BOOST_CHECK_EQUAL(sl.removeTail(), "a");
    sl.pushTail("1");
    sl.pushTail("2");
    BOOST_CHECK(sl.saveText("boost_sl.txt"));
    BOOST_CHECK(sl.saveBinary("boost_sl.bin"));
    SinglyLinkedList sl2;
    BOOST_CHECK(sl2.loadText("boost_sl.txt"));
    BOOST_CHECK(sl2.loadBinary("boost_sl.bin"));
    BOOST_CHECK_EQUAL(sl2.toString(), "[1, 2]");

    DoublyLinkedList dl;
    BOOST_CHECK_THROW(dl.removeHead(), runtime_error);
    BOOST_CHECK_THROW(dl.removeTail(), runtime_error);
    BOOST_CHECK_THROW(dl.headValue(), runtime_error);
    dl.pushHead("x");
    dl.pushTail("z");
    dl.insertBefore("z", "y");
    dl.insertAfter("z", "w");
    BOOST_CHECK_EQUAL(dl.find("y"), 1);
    BOOST_CHECK_EQUAL(dl.valuesReverse().front(), "w");
    BOOST_CHECK_EQUAL(dl.removeBefore("y"), "x");
    BOOST_CHECK_EQUAL(dl.removeAfter("z"), "w");
    BOOST_CHECK(dl.removeValue("y"));
    BOOST_CHECK_EQUAL(dl.removeHead(), "z");
    dl.pushTail("10");
    dl.pushTail("20");
    BOOST_CHECK(dl.saveText("boost_dl.txt"));
    BOOST_CHECK(dl.saveBinary("boost_dl.bin"));
    DoublyLinkedList dl2;
    BOOST_CHECK(dl2.loadText("boost_dl.txt"));
    BOOST_CHECK(dl2.loadBinary("boost_dl.bin"));
    BOOST_CHECK_EQUAL(dl2.toString(), "[10, 20]");
}

BOOST_AUTO_TEST_CASE(test_stack_queue_tree) {
    StackStructure st;
    BOOST_CHECK_THROW(st.pop(), runtime_error);
    BOOST_CHECK_THROW(st.top(), runtime_error);
    st.push("1");
    st.push("2");
    BOOST_CHECK_EQUAL(st.top(), "2");
    BOOST_CHECK(st.saveText("boost_st.txt"));
    BOOST_CHECK(st.saveBinary("boost_st.bin"));
    BOOST_CHECK_EQUAL(st.pop(), "2");
    StackStructure st2;
    BOOST_CHECK(st2.loadText("boost_st.txt"));
    BOOST_CHECK(st2.loadBinary("boost_st.bin"));
    BOOST_CHECK_EQUAL(st2.length(), 2u);

    QueueStructure q;
    BOOST_CHECK_THROW(q.pop(), runtime_error);
    BOOST_CHECK_THROW(q.front(), runtime_error);
    q.push("1");
    q.push("2");
    BOOST_CHECK_EQUAL(q.front(), "1");
    BOOST_CHECK(q.saveText("boost_q.txt"));
    BOOST_CHECK(q.saveBinary("boost_q.bin"));
    BOOST_CHECK_EQUAL(q.pop(), "1");
    QueueStructure q2;
    BOOST_CHECK(q2.loadText("boost_q.txt"));
    BOOST_CHECK(q2.loadBinary("boost_q.bin"));
    BOOST_CHECK_EQUAL(q2.length(), 2u);

    CompleteBinaryTree tree;
    for (int i = 1; i <= 7; ++i) {
        tree.insert(to_string(i));
    }
    BOOST_CHECK(tree.isComplete());
    BOOST_CHECK_EQUAL(tree.find("5"), 4);
    BOOST_CHECK_EQUAL(tree.find("55"), -1);
    BOOST_CHECK(tree.saveText("boost_tree.txt"));
    BOOST_CHECK(tree.saveBinary("boost_tree.bin"));
    CompleteBinaryTree tree2;
    BOOST_CHECK(tree2.loadText("boost_tree.txt"));
    BOOST_CHECK(tree2.loadBinary("boost_tree.bin"));
    BOOST_CHECK_EQUAL(tree2.size(), 7u);
}

BOOST_AUTO_TEST_CASE(test_hash_tables) {
    LinearProbingHashTable lh(7);
    BOOST_CHECK(lh.insert(1, "one"));
    BOOST_CHECK(lh.insert(8, "eight"));
    BOOST_CHECK(!lh.insert(8, "EIGHT"));
    BOOST_CHECK_EQUAL(lh.find(8).value(), "EIGHT");
    BOOST_CHECK(lh.remove(1));
    BOOST_CHECK(lh.saveText("boost_lh.txt"));
    BOOST_CHECK(lh.saveBinary("boost_lh.bin"));
    LinearProbingHashTable lh2;
    BOOST_CHECK(lh2.loadText("boost_lh.txt"));
    BOOST_CHECK(lh2.loadBinary("boost_lh.bin"));
    BOOST_CHECK_EQUAL(lh2.find(8).value(), "EIGHT");

    DoubleHashingHashTable dh(7);
    BOOST_CHECK(dh.insert(2, "two"));
    BOOST_CHECK(dh.insert(9, "nine"));
    BOOST_CHECK(!dh.insert(9, "NINE"));
    BOOST_CHECK_EQUAL(dh.find(9).value(), "NINE");
    BOOST_CHECK(dh.remove(2));
    BOOST_CHECK(dh.saveText("boost_dh.txt"));
    BOOST_CHECK(dh.saveBinary("boost_dh.bin"));
    DoubleHashingHashTable dh2;
    BOOST_CHECK(dh2.loadText("boost_dh.txt"));
    BOOST_CHECK(dh2.loadBinary("boost_dh.bin"));
    BOOST_CHECK_EQUAL(dh2.find(9).value(), "NINE");
}
