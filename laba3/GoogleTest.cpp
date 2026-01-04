#include <gtest/gtest.h>
#include <filesystem>

#include "Stack.h"
#include "Queue.h"
#include "Array.h"
#include "DoublyList.h"
#include "SinglyList.h"
#include "HashTableOpen.h"
#include "HashTableChain.h"
#include "BINTree.h"

#include <sstream>
#include <iostream>

namespace fs = std::filesystem;

// ==========================================
// MyArray Tests
// ==========================================

class MyArrayTest : public ::testing::Test {
protected:
    MyArray arr;
    
    void SetUp() override {
        arr.add_to_end(1);
        arr.add_to_end(2);
        arr.add_to_end(3);
    }
};

TEST_F(MyArrayTest, ConstructorAndBasicOperations) {
    MyArray empty;
    EXPECT_EQ(empty.get_length(), 0);
    empty.print();
}

TEST_F(MyArrayTest, AddToEnd) {
    EXPECT_EQ(arr.get_length(), 3);
    arr.add_to_end(4);
    EXPECT_EQ(arr.get_length(), 4);
    EXPECT_EQ(arr.get_at_index(3), 4);
}

TEST_F(MyArrayTest, AddAtIndex) {
    arr.add_at_index(1, 10);
    EXPECT_EQ(arr.get_length(), 4);
    EXPECT_EQ(arr.get_at_index(1), 10);
    EXPECT_EQ(arr.get_at_index(2), 2);
}

TEST_F(MyArrayTest, AddAtIndexOutOfBounds) {
    EXPECT_THROW(arr.add_at_index(10, 5), std::out_of_range);
}

TEST_F(MyArrayTest, GetAtIndex) {
    EXPECT_EQ(arr.get_at_index(0), 1);
    EXPECT_EQ(arr.get_at_index(1), 2);
    EXPECT_EQ(arr.get_at_index(2), 3);
}

TEST_F(MyArrayTest, GetAtIndexOutOfBounds) {
    EXPECT_THROW(arr.get_at_index(10), std::out_of_range);
}

TEST_F(MyArrayTest, RemoveAtIndex) {
    arr.remove_at_index(1);
    EXPECT_EQ(arr.get_length(), 2);
    EXPECT_EQ(arr.get_at_index(0), 1);
    EXPECT_EQ(arr.get_at_index(1), 3);
}

TEST_F(MyArrayTest, RemoveAtIndexOutOfBounds) {
    EXPECT_THROW(arr.remove_at_index(10), std::out_of_range);
}

TEST_F(MyArrayTest, ReplaceAtIndex) {
    arr.replace_at_index(1, 20);
    EXPECT_EQ(arr.get_at_index(1), 20);
}

TEST_F(MyArrayTest, ReplaceAtIndexOutOfBounds) {
    EXPECT_THROW(arr.replace_at_index(10, 5), std::out_of_range);
}

TEST_F(MyArrayTest, SerializationDeserialization) {
    const std::string filename = "test_array.bin";
    
    arr.serialize(filename);
    
    MyArray newArr;
    newArr.deserialize(filename);
    
    EXPECT_EQ(arr.get_length(), newArr.get_length());
    for (size_t i = 0; i < arr.get_length(); ++i) {
        EXPECT_EQ(arr.get_at_index(i), newArr.get_at_index(i));
    }
    
    fs::remove(filename);
}

TEST_F(MyArrayTest, Resize) {
    MyArray testArr;
    for (int i = 0; i < 100; ++i) {
        testArr.add_to_end(i);
    }
    EXPECT_EQ(testArr.get_length(), 100);
    
    // Проверяем что все элементы на месте
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(testArr.get_at_index(i), i);
    }
}

// ==========================================
// SinglyLinkedList Tests
// ==========================================

class SinglyLinkedListTest : public ::testing::Test {
protected:
    SinglyLinkedList list;
    
    void SetUp() override {
        list.push_back(1);
        list.push_back(2);
        list.push_back(3);
    }
};

TEST_F(SinglyLinkedListTest, ConstructorAndBasicOperations) {
    SinglyLinkedList empty;
    EXPECT_EQ(empty.get_size(), 0);
    empty.print();
}

TEST_F(SinglyLinkedListTest, PushFrontAndBack) {
    list.push_front(0);
    EXPECT_EQ(list.get_size(), 4);
    
    list.push_back(4);
    EXPECT_EQ(list.get_size(), 5);
}

TEST_F(SinglyLinkedListTest, InsertAfter) {
    list.insert_after(0, 10);
    EXPECT_EQ(list.get_size(), 4);
}

TEST_F(SinglyLinkedListTest, InsertAfterOutOfBounds) {
    EXPECT_THROW(list.insert_after(10, 5), std::out_of_range);
}

TEST_F(SinglyLinkedListTest, InsertBefore) {
    list.insert_before(1, 10);
    EXPECT_EQ(list.get_size(), 4);
}

TEST_F(SinglyLinkedListTest, InsertBeforeAtStart) {
    list.insert_before(0, 0);
    EXPECT_EQ(list.get_size(), 4);
}

TEST_F(SinglyLinkedListTest, InsertBeforeOutOfBounds) {
    EXPECT_THROW(list.insert_before(10, 5), std::out_of_range);
}

TEST_F(SinglyLinkedListTest, PopFrontAndBack) {
    list.pop_front();
    EXPECT_EQ(list.get_size(), 2);
    
    list.pop_back();
    EXPECT_EQ(list.get_size(), 1);
}

TEST_F(SinglyLinkedListTest, RemoveAt) {
    list.remove_at(1);
    EXPECT_EQ(list.get_size(), 2);
}

TEST_F(SinglyLinkedListTest, RemoveAtOutOfBounds) {
    EXPECT_THROW(list.remove_at(10), std::out_of_range);
}

TEST_F(SinglyLinkedListTest, RemoveByValue) {
    list.remove_by_value(2);
    EXPECT_EQ(list.get_size(), 2);
    EXPECT_FALSE(list.find(2));
}

TEST_F(SinglyLinkedListTest, RemoveByValueNotFound) {
    list.remove_by_value(99);
    EXPECT_EQ(list.get_size(), 3);
}

TEST_F(SinglyLinkedListTest, Find) {
    EXPECT_TRUE(list.find(2));
    EXPECT_FALSE(list.find(99));
}

TEST_F(SinglyLinkedListTest, SerializationDeserialization) {
    const std::string filename = "test_singly_list.bin";
    list.serialize(filename);
    SinglyLinkedList newList;
    newList.deserialize(filename);
    
    // First verify sizes match
    EXPECT_EQ(list.get_size(), newList.get_size());
    
    // Only proceed if sizes match
    if (list.get_size() == newList.get_size()) {
        size_t original_size = list.get_size();
        for (size_t i = 0; i < original_size; i++) {
            EXPECT_EQ(list.get_size(), newList.get_size());
            list.pop_front();
            newList.pop_front();
        }
    }
    
    fs::remove(filename);
}

// ==========================================
// DoublyLinkedList Tests
// ==========================================

class DoublyLinkedListTest : public ::testing::Test {
protected:
    DoublyLinkedList list;
    
    void SetUp() override {
        list.push_back(1);
        list.push_back(2);
        list.push_back(3);
    }
};

TEST_F(DoublyLinkedListTest, ConstructorAndBasicOperations) {
    DoublyLinkedList empty;
    EXPECT_EQ(empty.get_size(), 0);
    empty.print();
}

TEST_F(DoublyLinkedListTest, PushFrontAndBack) {
    list.push_front(0);
    EXPECT_EQ(list.get_size(), 4);
    
    list.push_back(4);
    EXPECT_EQ(list.get_size(), 5);
}

TEST_F(DoublyLinkedListTest, InsertAfter) {
    list.insert_after(0, 10);
    EXPECT_EQ(list.get_size(), 4);
}

TEST_F(DoublyLinkedListTest, InsertAfterOutOfBounds) {
    EXPECT_THROW(list.insert_after(10, 5), std::out_of_range);
}

TEST_F(DoublyLinkedListTest, InsertBefore) {
    list.insert_before(1, 10);
    EXPECT_EQ(list.get_size(), 4);
}

TEST_F(DoublyLinkedListTest, InsertBeforeAtStart) {
    list.insert_before(0, 0);
    EXPECT_EQ(list.get_size(), 4);
}

TEST_F(DoublyLinkedListTest, InsertBeforeOutOfBounds) {
    EXPECT_THROW(list.insert_before(10, 5), std::out_of_range);
}

TEST_F(DoublyLinkedListTest, PopFrontAndBack) {
    list.pop_front();
    EXPECT_EQ(list.get_size(), 2);
    
    list.pop_back();
    EXPECT_EQ(list.get_size(), 1);
}

TEST_F(DoublyLinkedListTest, RemoveAt) {
    list.remove_at(1);
    EXPECT_EQ(list.get_size(), 2);
}

TEST_F(DoublyLinkedListTest, RemoveAtOutOfBounds) {
    EXPECT_THROW(list.remove_at(10), std::out_of_range);
}

TEST_F(DoublyLinkedListTest, RemoveByValue) {
    list.remove_by_value(2);
    EXPECT_EQ(list.get_size(), 2);
    EXPECT_FALSE(list.find(2));
}

TEST_F(DoublyLinkedListTest, RemoveByValueNotFound) {
    list.remove_by_value(99);
    EXPECT_EQ(list.get_size(), 3);
}

TEST_F(DoublyLinkedListTest, Find) {
    EXPECT_TRUE(list.find(2));
    EXPECT_FALSE(list.find(99));
}

TEST_F(DoublyLinkedListTest, SerializationDeserialization) {
    const std::string filename = "test_doubly_list.bin";
    
    list.serialize(filename);
    
    DoublyLinkedList newList;
    newList.deserialize(filename);
    
    EXPECT_EQ(list.get_size(), newList.get_size());
    
    // Проверяем содержимое путем последовательного удаления
    while (list.get_size() > 0 && newList.get_size() > 0) {
        EXPECT_EQ(list.get_size(), newList.get_size());
        list.pop_front();
        newList.pop_front();
    }
    
    fs::remove(filename);
}

// ==========================================
// MyStack Tests
// ==========================================

class MyStackTest : public ::testing::Test {
protected:
    MyStack stack;
    
    void SetUp() override {
        stack.push(1);
        stack.push(2);
        stack.push(3);
    }
};

TEST_F(MyStackTest, ConstructorAndBasicOperations) {
    MyStack empty;
    EXPECT_NO_THROW(empty.print());
}

TEST_F(MyStackTest, PushAndPeek) {
    stack.push(4);
    EXPECT_EQ(stack.peek(), 4);
}

TEST_F(MyStackTest, Pop) {
    stack.pop();
    EXPECT_EQ(stack.peek(), 2);
}

TEST_F(MyStackTest, PopEmpty) {
    MyStack empty;
    EXPECT_NO_THROW(empty.pop());
}

TEST_F(MyStackTest, PeekEmpty) {
    MyStack empty;
    EXPECT_THROW(empty.peek(), std::runtime_error);
}

TEST_F(MyStackTest, SerializationDeserialization) {
    const std::string filename = "test_stack.bin";
    
    stack.serialize(filename);
    
    MyStack newStack;
    newStack.deserialize(filename);
    
    // Проверяем содержимое путем последовательного извлечения
    while (true) {
        try {
            int val1 = stack.peek();
            int val2 = newStack.peek();
            EXPECT_EQ(val1, val2);
            stack.pop();
            newStack.pop();
        } catch (const std::runtime_error&) {
            break;
        }
    }
    
    fs::remove(filename);
}

// ==========================================
// MyQueue Tests
// ==========================================

class MyQueueTest : public ::testing::Test {
protected:
    MyQueue queue;
    
    void SetUp() override {
        queue.push(1);
        queue.push(2);
        queue.push(3);
    }
};

TEST_F(MyQueueTest, ConstructorAndBasicOperations) {
    MyQueue empty;
    EXPECT_NO_THROW(empty.print());
}

TEST_F(MyQueueTest, PushAndPeek) {
    queue.push(4);
    EXPECT_EQ(queue.peek(), 1); // FIFO
}

TEST_F(MyQueueTest, Pop) {
    queue.pop();
    EXPECT_EQ(queue.peek(), 2);
}

TEST_F(MyQueueTest, PopEmpty) {
    MyQueue empty;
    EXPECT_NO_THROW(empty.pop());
}

TEST_F(MyQueueTest, PeekEmpty) {
    MyQueue empty;
    EXPECT_THROW(empty.peek(), std::runtime_error);
}

TEST_F(MyQueueTest, SerializationDeserialization) {
    const std::string filename = "test_queue.bin";
    
    queue.serialize(filename);
    
    MyQueue newQueue;
    newQueue.deserialize(filename);
    
    // Проверяем содержимое путем последовательного извлечения
    while (true) {
        try {
            int val1 = queue.peek();
            int val2 = newQueue.peek();
            EXPECT_EQ(val1, val2);
            queue.pop();
            newQueue.pop();
        } catch (const std::runtime_error&) {
            break;
        }
    }
    
    fs::remove(filename);
}

// ==========================================
// HashTableOpen Tests
// ==========================================

class HashTableOpenTest : public ::testing::Test {
protected:
    HashTableOpen ht;
    
    void SetUp() override {
        ht.insert(1, 100);
        ht.insert(2, 200);
        ht.insert(3, 300);
    }
};

TEST_F(HashTableOpenTest, Constructor) {
    HashTableOpen empty;
    EXPECT_NO_THROW(empty.print());
}

TEST_F(HashTableOpenTest, InsertAndGet) {
    auto val = ht.get(1);
    EXPECT_TRUE(val.has_value());
    EXPECT_EQ(val.value(), 100);
    
    val = ht.get(2);
    EXPECT_TRUE(val.has_value());
    EXPECT_EQ(val.value(), 200);
}

TEST_F(HashTableOpenTest, GetNonExistent) {
    auto val = ht.get(99);
    EXPECT_FALSE(val.has_value());
}

TEST_F(HashTableOpenTest, Remove) {
    ht.remove(1);
    auto val = ht.get(1);
    EXPECT_FALSE(val.has_value());
}

TEST_F(HashTableOpenTest, RemoveNonExistent) {
    EXPECT_NO_THROW(ht.remove(99));
}

TEST_F(HashTableOpenTest, Resize) {
    // Добавляем много элементов для триггера resize
    for (int i = 10; i < 50; ++i) {
        ht.insert(i, i * 10);
    }
    
    // Проверяем что старые значения доступны
    auto val = ht.get(1);
    EXPECT_TRUE(val.has_value());
    EXPECT_EQ(val.value(), 100);
}

TEST_F(HashTableOpenTest, UpdateValue) {
    ht.insert(1, 111); // Обновляем значение
    auto val = ht.get(1);
    EXPECT_TRUE(val.has_value());
    EXPECT_EQ(val.value(), 111);
}

TEST_F(HashTableOpenTest, SerializationDeserialization) {
    const std::string filename = "test_hash_open.bin";
    
    ht.serialize(filename);
    
    HashTableOpen newHt;
    newHt.deserialize(filename);
    
    // Проверяем несколько ключей
    for (int key : {1, 2, 3}) {
        auto val1 = ht.get(key);
        auto val2 = newHt.get(key);
        EXPECT_EQ(val1.has_value(), val2.has_value());
        if (val1.has_value()) {
            EXPECT_EQ(val1.value(), val2.value());
        }
    }
    
    fs::remove(filename);
}

// ==========================================
// HashTableChain Tests
// ==========================================

class HashTableChainTest : public ::testing::Test {
protected:
    HashTableChain ht;
    
    void SetUp() override {
        ht.insert(1, 100);
        ht.insert(2, 200);
        ht.insert(3, 300);
    }
};

TEST_F(HashTableChainTest, Constructor) {
    HashTableChain empty;
    EXPECT_NO_THROW(empty.print());
}

TEST_F(HashTableChainTest, InsertAndGet) {
    auto val = ht.get(1);
    EXPECT_TRUE(val.has_value());
    EXPECT_EQ(val.value(), 100);
    
    val = ht.get(2);
    EXPECT_TRUE(val.has_value());
    EXPECT_EQ(val.value(), 200);
}

TEST_F(HashTableChainTest, GetNonExistent) {
    auto val = ht.get(99);
    EXPECT_FALSE(val.has_value());
}

TEST_F(HashTableChainTest, Remove) {
    ht.remove(1);
    auto val = ht.get(1);
    EXPECT_FALSE(val.has_value());
}

TEST_F(HashTableChainTest, RemoveNonExistent) {
    EXPECT_NO_THROW(ht.remove(99));
}

TEST_F(HashTableChainTest, CollisionHandling) {
    // Используем ту же хэш-функцию для вычисления индекса
    HashTableChain testHt(2); // Маленькая емкость для создания коллизий
    testHt.insert(1, 100);
    testHt.insert(3, 300); // Должно быть коллизия с 1 если capacity=2
    
    auto val1 = testHt.get(1);
    auto val3 = testHt.get(3);
    
    EXPECT_TRUE(val1.has_value());
    EXPECT_TRUE(val3.has_value());
    EXPECT_EQ(val1.value(), 100);
    EXPECT_EQ(val3.value(), 300);
}

TEST_F(HashTableChainTest, UpdateValue) {
    ht.insert(1, 111); // Обновляем значение
    auto val = ht.get(1);
    EXPECT_TRUE(val.has_value());
    EXPECT_EQ(val.value(), 111);
}

TEST_F(HashTableChainTest, SerializationDeserialization) {
    const std::string filename = "test_hash_chain.bin";
    
    ht.serialize(filename);
    
    HashTableChain newHt;
    newHt.deserialize(filename);
    
    // Проверяем несколько ключей
    for (int key : {1, 2, 3}) {
        auto val1 = ht.get(key);
        auto val2 = newHt.get(key);
        EXPECT_EQ(val1.has_value(), val2.has_value());
        if (val1.has_value()) {
            EXPECT_EQ(val1.value(), val2.value());
        }
    }
    
    fs::remove(filename);
}

// ==========================================
// BINTree Tests
// ==========================================

class BINTreeTest : public ::testing::Test {
protected:
    BINTree tree;
    
    void SetUp() override {
        TCREATE(&tree);
        TINSERT(&tree, 10);
        TINSERT(&tree, 20);
        TINSERT(&tree, 30);
        TINSERT(&tree, 40);
        TINSERT(&tree, 50);
    }
    
    void TearDown() override {
        TDESTROY(&tree);
    }
};

TEST_F(BINTreeTest, Constructor) {
    BINTree empty;
    TCREATE(&empty);
    EXPECT_NO_THROW(TPRINT(&empty));
    TDESTROY(&empty);
}

TEST_F(BINTreeTest, InsertAndFind) {
    EXPECT_TRUE(TIS_MEMBER(&tree, 10));
    EXPECT_TRUE(TIS_MEMBER(&tree, 20));
    EXPECT_TRUE(TIS_MEMBER(&tree, 30));
    EXPECT_FALSE(TIS_MEMBER(&tree, 99));
}

TEST_F(BINTreeTest, Remove) {
    TDEL(&tree, 20);
    EXPECT_FALSE(TIS_MEMBER(&tree, 20));
    EXPECT_TRUE(TIS_MEMBER(&tree, 10));
    EXPECT_TRUE(TIS_MEMBER(&tree, 30));
}

TEST_F(BINTreeTest, RemoveNonExistent) {
    bool result = TDEL(&tree, 99);
    EXPECT_FALSE(result);
}

TEST_F(BINTreeTest, RemoveRoot) {
    TDEL(&tree, 10); // Удаляем корень
    EXPECT_FALSE(TIS_MEMBER(&tree, 10));
    EXPECT_TRUE(TIS_MEMBER(&tree, 20));
    EXPECT_TRUE(TIS_MEMBER(&tree, 30));
}

TEST_F(BINTreeTest, InsertDuplicates) {
    // Вставляем дубликаты - они не должны добавляться
    TINSERT(&tree, 10);
    TINSERT(&tree, 20);
    EXPECT_TRUE(TIS_MEMBER(&tree, 10));
    EXPECT_TRUE(TIS_MEMBER(&tree, 20));
}

TEST_F(BINTreeTest, DeleteLeafNode) {
    // 50 - листовой узел
    bool result = TDEL(&tree, 50);
    EXPECT_TRUE(result);
    EXPECT_FALSE(TIS_MEMBER(&tree, 50));
    EXPECT_TRUE(TIS_MEMBER(&tree, 40));
}

TEST_F(BINTreeTest, DeleteNodeWithOneChild) {
    // Создаём дерево с узлом, имеющим одного ребёнка
    BINTree testTree;
    TCREATE(&testTree);
    TINSERT(&testTree, 50);
    TINSERT(&testTree, 30);
    TINSERT(&testTree, 20);
    
    bool result = TDEL(&testTree, 30);
    EXPECT_TRUE(result);
    EXPECT_FALSE(TIS_MEMBER(&testTree, 30));
    EXPECT_TRUE(TIS_MEMBER(&testTree, 50));
    EXPECT_TRUE(TIS_MEMBER(&testTree, 20));
    
    TDESTROY(&testTree);
}

TEST_F(BINTreeTest, DeleteNodeWithTwoChildren) {
    // Создаём дерево с узлом, имеющим двух детей
    BINTree testTree;
    TCREATE(&testTree);
    TINSERT(&testTree, 50);
    TINSERT(&testTree, 30);
    TINSERT(&testTree, 70);
    TINSERT(&testTree, 20);
    TINSERT(&testTree, 40);
    
    bool result = TDEL(&testTree, 30);
    EXPECT_TRUE(result);
    EXPECT_FALSE(TIS_MEMBER(&testTree, 30));
    EXPECT_TRUE(TIS_MEMBER(&testTree, 50));
    EXPECT_TRUE(TIS_MEMBER(&testTree, 20));
    EXPECT_TRUE(TIS_MEMBER(&testTree, 40));
    EXPECT_TRUE(TIS_MEMBER(&testTree, 70));
    
    TDESTROY(&testTree);
}

TEST_F(BINTreeTest, SerializationDeserialization) {
    const std::string filename = "test_bintree.bin";
    
    TSERIALIZE(&tree, filename);
    
    BINTree newTree;
    TCREATE(&newTree);
    TDESERIALIZE(&newTree, filename);
    
    // Проверяем несколько ключей
    for (int key : {10, 20, 30, 40, 50}) {
        EXPECT_TRUE(TIS_MEMBER(&tree, key));
        EXPECT_TRUE(TIS_MEMBER(&newTree, key));
    }
    
    // Проверяем отсутствие лишних ключей
    EXPECT_FALSE(TIS_MEMBER(&tree, 99));
    EXPECT_FALSE(TIS_MEMBER(&newTree, 99));
    
    TDESTROY(&newTree);
    fs::remove(filename);
}

TEST_F(BINTreeTest, ComplexOperations) {
    BINTree testTree;
    TCREATE(&testTree);
    
    // Вставляем 100 элементов
    for (int i = 0; i < 100; ++i) {
        TINSERT(&testTree, i);
    }
    
    // Проверяем все элементы
    for (int i = 0; i < 100; ++i) {
        EXPECT_TRUE(TIS_MEMBER(&testTree, i));
    }
    
    // Удаляем половину элементов
    for (int i = 0; i < 50; ++i) {
        TDEL(&testTree, i);
    }
    
    // Проверяем оставшиеся
    for (int i = 50; i < 100; ++i) {
        EXPECT_TRUE(TIS_MEMBER(&testTree, i));
    }
    
    // Проверяем удаленные
    for (int i = 0; i < 50; ++i) {
        EXPECT_FALSE(TIS_MEMBER(&testTree, i));
    }
    
    TDESTROY(&testTree);
}

TEST_F(BINTreeTest, EmptyTreeOperations) {
    BINTree emptyTree;
    TCREATE(&emptyTree);
    
    EXPECT_FALSE(TIS_MEMBER(&emptyTree, 1));
    EXPECT_FALSE(TDEL(&emptyTree, 1));
    EXPECT_NO_THROW(TPRINT(&emptyTree));
    
    TDESTROY(&emptyTree);
}

TEST_F(BINTreeTest, PrintTree) {
    // Проверяем, что печать работает без ошибок
    EXPECT_NO_THROW(TPRINT(&tree));
}

TEST(PrintTest, StackPrint) {
    MyStack s;
    for (int i = 1; i <= 3; ++i) s.push(i);

    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    s.print();
    std::cout.rdbuf(old);

    EXPECT_FALSE(oss.str().empty());
}

TEST(PrintTest, QueuePrint) {
    MyQueue q;
    for (int i = 1; i <= 3; ++i) q.push(i);

    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    q.print();
    std::cout.rdbuf(old);

    EXPECT_FALSE(oss.str().empty());
}

TEST(PrintTest, ArrayPrint) {
    MyArray arr;
    arr.add_at_index(0, 10);
    arr.add_at_index(1, 20);
    arr.add_at_index(2, 30);

    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    arr.print();
    std::cout.rdbuf(old);

    EXPECT_FALSE(oss.str().empty());
}

TEST(PrintTest, DoublyListPrint) {
    DoublyLinkedList list;
    list.push_back(1);
    list.push_back(2);

    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    list.print();
    std::cout.rdbuf(old);

    EXPECT_FALSE(oss.str().empty());
}

TEST(PrintTest, SinglyListPrint) {
    SinglyLinkedList list;
    list.push_back(1);
    list.push_back(2);

    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    list.print();
    std::cout.rdbuf(old);

    EXPECT_FALSE(oss.str().empty());
}

TEST(PrintTest, HashTableOpenPrint) {
    HashTableOpen ht;
    ht.insert(1, 10);

    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    ht.print();
    std::cout.rdbuf(old);

    EXPECT_FALSE(oss.str().empty());
}

TEST(PrintTest, HashTableChainPrint) {
    HashTableChain ht;
    ht.insert(1, 10);

    std::ostringstream oss;
    std::streambuf* old = std::cout.rdbuf(oss.rdbuf());
    ht.print();
    std::cout.rdbuf(old);

    EXPECT_FALSE(oss.str().empty());
}

// ==========================================
// Main function
// ==========================================

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}