#include "ArrayStructure.hpp"
#include "CompleteBinaryTree.hpp"
#include "DoubleHashingHashTable.hpp"
#include "DoublyLinkedList.hpp"
#include "LinearProbingHashTable.hpp"
#include "QueueStructure.hpp"
#include "SinglyLinkedList.hpp"
#include "StackStructure.hpp"

#include <gtest/gtest.h>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

//массив
TEST(ArrayStructureTest, PushInsertGetSetRemove) {
    ArrayStructure arr;
    EXPECT_TRUE(arr.empty());
    arr.pushBack("a");
    arr.pushBack("c");
    arr.insert(1, "b");
    arr.insert(0, "start");
    arr.pushBack("end");
    EXPECT_EQ(arr.length(), 5u);
    EXPECT_EQ(arr.get(0), "start");
    EXPECT_EQ(arr.get(2), "b");
    arr.set(2, "B");
    EXPECT_EQ(arr.get(2), "B");
    EXPECT_EQ(arr.removeAt(0), "start");
    EXPECT_EQ(arr.toString(), "[a, B, c, end]");
    arr.clear();
    EXPECT_TRUE(arr.empty());
}

TEST(ArrayStructureTest, OutOfRangeAndCopyMove) {
    ArrayStructure arr;
    arr.pushBack("x");
    arr.pushBack("y");
    EXPECT_THROW(arr.insert(5, "z"), out_of_range);
    EXPECT_THROW(arr.get(2), out_of_range);
    EXPECT_THROW(arr.set(2, "z"), out_of_range);
    EXPECT_THROW(arr.removeAt(2), out_of_range);

    ArrayStructure copy(arr);
    EXPECT_EQ(copy.toString(), "[x, y]");
    ArrayStructure assigned;
    assigned = copy;
    assigned = assigned;
    EXPECT_EQ(assigned.length(), 2u);

    ArrayStructure moved(std::move(copy));
    EXPECT_EQ(moved.toString(), "[x, y]");
    ArrayStructure moveAssigned;
    moveAssigned = std::move(moved);
    moveAssigned = std::move(moveAssigned);
    EXPECT_EQ(moveAssigned.length(), 2u);
}

TEST(ArrayStructureTest, SerializationTextAndBinary) {
    ArrayStructure arr;
    arr.pushBack("line1\\ok");
    arr.pushBack("line2\nnewline\rret");
    arr.pushBack("");

    EXPECT_TRUE(arr.saveText("gtest_arr.txt"));
    ArrayStructure fromText;
    EXPECT_TRUE(fromText.loadText("gtest_arr.txt"));
    EXPECT_EQ(fromText.toString(), arr.toString());
    EXPECT_EQ(fromText.length(), arr.length());
    EXPECT_EQ(fromText.get(1), arr.get(1));

    EXPECT_TRUE(arr.saveBinary("gtest_arr.bin"));
    ArrayStructure fromBin;
    EXPECT_TRUE(fromBin.loadBinary("gtest_arr.bin"));
    EXPECT_EQ(fromBin.toString(), arr.toString());
    EXPECT_EQ(fromBin.length(), arr.length());
    EXPECT_EQ(fromBin.get(1), arr.get(1));

    EXPECT_FALSE(fromText.loadText("missing_file_xyz.txt"));
    EXPECT_FALSE(fromBin.loadBinary("missing_file_xyz.bin"));
    EXPECT_FALSE(arr.saveText("/nonexistent_dir_123/out.txt"));
    EXPECT_FALSE(arr.saveBinary("/nonexistent_dir_123/out.bin"));

    ofstream badText("gtest_bad_arr.txt");
    badText << "abc\n";
    badText.close();
    EXPECT_FALSE(fromText.loadText("gtest_bad_arr.txt"));

    ofstream badText2("gtest_bad_arr2.txt");
    badText2 << "5\nonly_one_line\n";
    badText2.close();
    EXPECT_FALSE(fromText.loadText("gtest_bad_arr2.txt"));

    ofstream badBin("gtest_bad_arr.bin", ios::binary);
    uint64_t badCount = 999999999ULL;
    badBin.write(reinterpret_cast<const char*>(&badCount), sizeof(badCount));
    badBin.close();
    EXPECT_FALSE(fromBin.loadBinary("gtest_bad_arr.bin"));
}

//односвязный список
TEST(SinglyLinkedListTest, OperationsAndErrors) {
    SinglyLinkedList list;
    EXPECT_TRUE(list.empty());
    EXPECT_THROW(list.removeHead(), runtime_error);
    EXPECT_THROW(list.removeTail(), runtime_error);
    EXPECT_THROW(list.headValue(), runtime_error);
    EXPECT_THROW(list.insertBefore("a", "x"), runtime_error);

    list.pushTail("b");
    list.pushHead("a");
    list.pushTail("d");
    list.insertBefore("d", "c");
    list.insertBefore("a", "zero");
    list.insertAfter("d", "e");
    EXPECT_EQ(list.headValue(), "zero");
    EXPECT_EQ(list.find("c"), 3);
    EXPECT_EQ(list.find("none"), -1);
    EXPECT_EQ(list.length(), 6u);

    EXPECT_EQ(list.removeBefore("a"), "zero");
    EXPECT_EQ(list.removeBefore("c"), "b");
    EXPECT_EQ(list.removeAfter("d"), "e");
    EXPECT_EQ(list.removeTail(), "d");
    EXPECT_TRUE(list.removeValue("c"));
    EXPECT_FALSE(list.removeValue("missing"));
    EXPECT_TRUE(list.removeValue("a"));
    EXPECT_TRUE(list.empty());

    list.pushTail("single");
    EXPECT_EQ(list.removeTail(), "single");

    list.pushTail("m");
    EXPECT_THROW(list.insertBefore("x", "y"), runtime_error);
    EXPECT_THROW(list.insertAfter("x", "y"), runtime_error);
    EXPECT_THROW(list.removeBefore("m"), runtime_error);
    EXPECT_THROW(list.removeBefore("x"), runtime_error);
    EXPECT_THROW(list.removeAfter("m"), runtime_error);
    EXPECT_THROW(list.removeAfter("x"), runtime_error);
}

TEST(SinglyLinkedListTest, CopyMoveAndSerialization) {
    SinglyLinkedList list;
    list.pushTail("1");
    list.pushTail("2");
    list.pushTail("3");

    SinglyLinkedList copy(list);
    SinglyLinkedList assigned;
    assigned = copy;
    assigned = assigned;
    SinglyLinkedList moved(std::move(copy));
    SinglyLinkedList moveAssigned;
    moveAssigned = std::move(moved);
    moveAssigned = std::move(moveAssigned);
    EXPECT_EQ(moveAssigned.toString(), "[1, 2, 3]");

    EXPECT_TRUE(list.saveText("gtest_slist.txt"));
    SinglyLinkedList fromText;
    EXPECT_TRUE(fromText.loadText("gtest_slist.txt"));
    EXPECT_EQ(fromText.toString(), "[1, 2, 3]");

    EXPECT_TRUE(list.saveBinary("gtest_slist.bin"));
    SinglyLinkedList fromBin;
    EXPECT_TRUE(fromBin.loadBinary("gtest_slist.bin"));
    EXPECT_EQ(fromBin.toString(), "[1, 2, 3]");

    EXPECT_FALSE(fromText.loadText("missing.txt"));
    EXPECT_FALSE(fromBin.loadBinary("missing.bin"));
}

//двусвязный список
TEST(DoublyLinkedListTest, OperationsAndSerialization) {
    DoublyLinkedList list;
    EXPECT_THROW(list.removeHead(), runtime_error);
    EXPECT_THROW(list.removeTail(), runtime_error);
    EXPECT_THROW(list.headValue(), runtime_error);

    list.pushHead("b");
    list.pushHead("a");
    list.pushTail("d");
    list.insertBefore("a", "head");
    list.insertBefore("d", "c");
    list.insertAfter("d", "tail");
    list.insertAfter("a", "ab");
    EXPECT_EQ(list.headValue(), "head");
    EXPECT_EQ(list.find("c"), 4);
    EXPECT_EQ(list.find("none"), -1);

    EXPECT_EQ(list.removeBefore("a"), "head");
    EXPECT_EQ(list.removeAfter("d"), "tail");
    EXPECT_TRUE(list.removeValue("ab"));
    EXPECT_FALSE(list.removeValue("none"));
    EXPECT_EQ(list.removeTail(), "d");
    EXPECT_EQ(list.removeHead(), "a");
    EXPECT_EQ(list.valuesReverse(), (vector<string>{"c", "b"}));

    EXPECT_THROW(list.insertBefore("none", "x"), runtime_error);
    EXPECT_THROW(list.insertAfter("none", "x"), runtime_error);
    EXPECT_THROW(list.removeBefore("b"), runtime_error);
    EXPECT_THROW(list.removeBefore("none"), runtime_error);
    EXPECT_THROW(list.removeAfter("c"), runtime_error);
    EXPECT_THROW(list.removeAfter("none"), runtime_error);

    DoublyLinkedList copy(list);
    DoublyLinkedList assigned;
    assigned = copy;
    assigned = assigned;
    DoublyLinkedList moved(std::move(copy));
    DoublyLinkedList moveAssigned;
    moveAssigned = std::move(moved);
    moveAssigned = std::move(moveAssigned);
    EXPECT_EQ(moveAssigned.toString(), "[b, c]");

    EXPECT_TRUE(list.saveText("gtest_dlist.txt"));
    DoublyLinkedList fromText;
    EXPECT_TRUE(fromText.loadText("gtest_dlist.txt"));
    EXPECT_EQ(fromText.toString(), "[b, c]");

    EXPECT_TRUE(list.saveBinary("gtest_dlist.bin"));
    DoublyLinkedList fromBin;
    EXPECT_TRUE(fromBin.loadBinary("gtest_dlist.bin"));
    EXPECT_EQ(fromBin.toString(), "[b, c]");

    EXPECT_FALSE(fromText.loadText("missing.txt"));
    EXPECT_FALSE(fromBin.loadBinary("missing.bin"));
}

//стек и очередь
TEST(StackAndQueueTest, OperationsAndSerialization) {
    StackStructure st;
    EXPECT_TRUE(st.empty());
    EXPECT_THROW(st.pop(), runtime_error);
    EXPECT_THROW(st.top(), runtime_error);
    st.push("10");
    st.push("20");
    EXPECT_EQ(st.top(), "20");
    EXPECT_EQ(st.length(), 2u);
    EXPECT_EQ(st.toString(), "[20, 10]");
    EXPECT_TRUE(st.saveText("gtest_stack.txt"));
    EXPECT_TRUE(st.saveBinary("gtest_stack.bin"));
    EXPECT_EQ(st.pop(), "20");
    st.clear();
    EXPECT_TRUE(st.empty());

    StackStructure stText;
    EXPECT_TRUE(stText.loadText("gtest_stack.txt"));
    EXPECT_EQ(stText.values(), (vector<string>{"20", "10"}));
    StackStructure stBin;
    EXPECT_TRUE(stBin.loadBinary("gtest_stack.bin"));
    EXPECT_EQ(stBin.values(), (vector<string>{"20", "10"}));

    QueueStructure q;
    EXPECT_TRUE(q.empty());
    EXPECT_THROW(q.pop(), runtime_error);
    EXPECT_THROW(q.front(), runtime_error);
    q.push("one");
    q.push("two");
    EXPECT_EQ(q.front(), "one");
    EXPECT_EQ(q.length(), 2u);
    EXPECT_EQ(q.toString(), "[one, two]");
    EXPECT_TRUE(q.saveText("gtest_queue.txt"));
    EXPECT_TRUE(q.saveBinary("gtest_queue.bin"));
    EXPECT_EQ(q.pop(), "one");
    q.clear();
    EXPECT_TRUE(q.empty());

    QueueStructure qText;
    EXPECT_TRUE(qText.loadText("gtest_queue.txt"));
    EXPECT_EQ(qText.values(), (vector<string>{"one", "two"}));
    QueueStructure qBin;
    EXPECT_TRUE(qBin.loadBinary("gtest_queue.bin"));
    EXPECT_EQ(qBin.values(), (vector<string>{"one", "two"}));
}

//дерево
TEST(CompleteBinaryTreeTest, InsertFindCompleteAndSerialization) {
    CompleteBinaryTree tree;
    EXPECT_TRUE(tree.empty());
    EXPECT_TRUE(tree.isComplete());
    EXPECT_EQ(tree.find("x"), -1);

    for (int i = 1; i <= 7; ++i) {
        tree.insert(to_string(i));
    }
    EXPECT_EQ(tree.size(), 7u);
    EXPECT_TRUE(tree.isComplete());
    EXPECT_EQ(tree.find("4"), 3);
    EXPECT_EQ(tree.find("99"), -1);
    EXPECT_EQ(tree.toString(), "[1, 2, 3, 4, 5, 6, 7]");

    CompleteBinaryTree copy(tree);
    CompleteBinaryTree assigned;
    assigned = copy;
    EXPECT_EQ(assigned.values(), tree.values());

    EXPECT_TRUE(tree.saveText("gtest_tree.txt"));
    CompleteBinaryTree tText;
    EXPECT_TRUE(tText.loadText("gtest_tree.txt"));
    EXPECT_EQ(tText.values(), tree.values());

    EXPECT_TRUE(tree.saveBinary("gtest_tree.bin"));
    CompleteBinaryTree tBin;
    EXPECT_TRUE(tBin.loadBinary("gtest_tree.bin"));
    EXPECT_EQ(tBin.values(), tree.values());

    EXPECT_FALSE(tText.loadText("missing.txt"));
    EXPECT_FALSE(tBin.loadBinary("missing.bin"));

    tree.clear();
    EXPECT_TRUE(tree.empty());
}

//хеш-таблицы
TEST(HashTableTest, LinearProbingOperationsAndSerialization) {
    LinearProbingHashTable ht(5);
    EXPECT_TRUE(ht.empty());
    EXPECT_EQ(ht.capacity(), 5u);
    EXPECT_TRUE(ht.insert(1, "a"));
    EXPECT_TRUE(ht.insert(6, "b"));
    EXPECT_TRUE(ht.insert(-4, "neg"));
    EXPECT_FALSE(ht.insert(6, "B"));
    EXPECT_EQ(ht.find(6).value(), "B");
    EXPECT_FALSE(ht.find(99).has_value());
    EXPECT_TRUE(ht.remove(1));
    EXPECT_FALSE(ht.remove(1));
    EXPECT_FALSE(ht.remove(99));
    EXPECT_TRUE(ht.insert(11, "reused_slot"));
    EXPECT_GT(ht.probes(), 0u);
    ht.resetProbes();
    EXPECT_EQ(ht.probes(), 0u);
    EXPECT_FALSE(ht.toString().empty());

    EXPECT_TRUE(ht.saveText("gtest_linhash.txt"));
    LinearProbingHashTable htText;
    EXPECT_TRUE(htText.loadText("gtest_linhash.txt"));
    EXPECT_EQ(htText.find(11).value(), "reused_slot");

    EXPECT_TRUE(ht.saveBinary("gtest_linhash.bin"));
    LinearProbingHashTable htBin;
    EXPECT_TRUE(htBin.loadBinary("gtest_linhash.bin"));
    EXPECT_EQ(htBin.find(6).value(), "B");

    //проверка переполнения
    LinearProbingHashTable full(2);
    EXPECT_TRUE(full.insert(1, "1"));
    EXPECT_TRUE(full.insert(2, "2"));
    EXPECT_FALSE(full.insert(3, "3"));
    EXPECT_FALSE(full.find(3).has_value());
    EXPECT_FALSE(full.remove(3));
    EXPECT_TRUE(full.remove(1));
    EXPECT_TRUE(full.insert(3, "3"));
    full.clear();
    EXPECT_TRUE(full.empty());
}

TEST(HashTableTest, DoubleHashingOperationsAndSerialization) {
    DoubleHashingHashTable ht(6);
    EXPECT_TRUE(ht.empty());
    EXPECT_EQ(ht.capacity(), 7u);
    EXPECT_TRUE(ht.insert(1, "a"));
    EXPECT_TRUE(ht.insert(8, "b"));
    EXPECT_TRUE(ht.insert(15, "c"));
    EXPECT_FALSE(ht.insert(8, "B"));
    EXPECT_EQ(ht.find(15).value(), "c");
    EXPECT_FALSE(ht.find(77).has_value());
    EXPECT_TRUE(ht.remove(8));
    EXPECT_FALSE(ht.remove(8));
    EXPECT_TRUE(ht.insert(22, "d"));
    EXPECT_EQ(ht.size(), 3u);
    EXPECT_GT(ht.probes(), 0u);
    ht.resetProbes();
    EXPECT_EQ(ht.probes(), 0u);
    EXPECT_FALSE(ht.toString().empty());

    EXPECT_TRUE(ht.saveText("gtest_dblhash.txt"));
    DoubleHashingHashTable htText;
    EXPECT_TRUE(htText.loadText("gtest_dblhash.txt"));
    EXPECT_EQ(htText.find(22).value(), "d");

    EXPECT_TRUE(ht.saveBinary("gtest_dblhash.bin"));
    DoubleHashingHashTable htBin;
    EXPECT_TRUE(htBin.loadBinary("gtest_dblhash.bin"));
    EXPECT_EQ(htBin.find(15).value(), "c");

    EXPECT_FALSE(htText.loadText("missing.txt"));
    EXPECT_FALSE(htBin.loadBinary("missing.bin"));
    EXPECT_FALSE(ht.saveText("/nonexistent_dir_123/h.txt"));
    EXPECT_FALSE(ht.saveBinary("/nonexistent_dir_123/h.bin"));

    ofstream badPairText("gtest_bad_pair.txt");
    badPairText << "5 1\nbadline\n";
    badPairText.close();
    EXPECT_FALSE(htText.loadText("gtest_bad_pair.txt"));

    ofstream badPairText2("gtest_bad_pair2.txt");
    badPairText2 << "5 1\n12x val\n";
    badPairText2.close();
    EXPECT_FALSE(htText.loadText("gtest_bad_pair2.txt"));

    ofstream badPairBin("gtest_bad_pair.bin", ios::binary);
    uint64_t badCap = 1;
    uint64_t badCnt = 0;
    badPairBin.write(reinterpret_cast<const char*>(&badCap), sizeof(badCap));
    badPairBin.write(reinterpret_cast<const char*>(&badCnt), sizeof(badCnt));
    badPairBin.close();
    EXPECT_FALSE(htBin.loadBinary("gtest_bad_pair.bin"));

    ht.clear();
    EXPECT_TRUE(ht.empty());
}
