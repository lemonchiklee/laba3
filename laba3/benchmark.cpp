#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <iomanip>
#include <string>
#include <sstream>
#include <algorithm>
#include <functional>
#include <cstring>

// Include all data structure headers
#include "Array.h"
#include "SinglyList.h"
#include "DoublyList.h"
#include "Stack.h"
#include "Queue.h"
#include "HashTableChain.h"
#include "HashTableOpen.h"
#include "BINTree.h"

// ============================================================================
// BENCHMARK RESULT STRUCTURE
// ============================================================================

struct BenchmarkResult {
    std::string operation;
    std::string dataStructure;
    int numElements;
    double durationMs;
    double opsPerSecond;
    size_t memoryUsed;
};

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

class Timer {
private:
    std::chrono::high_resolution_clock::time_point start_time;
public:
    void start() {
        start_time = std::chrono::high_resolution_clock::now();
    }
    
    double elapsedMs() const {
        auto end_time = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(end_time - start_time).count();
    }
    
    double elapsedUs() const {
        auto end_time = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::micro>(end_time - start_time).count();
    }
};

std::vector<int> generateRandomData(int n) {
    std::vector<int> data(n);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, n * 10);
    for (int i = 0; i < n; ++i) {
        data[i] = dis(gen);
    }
    return data;
}

std::vector<int> generateSequentialData(int n) {
    std::vector<int> data(n);
    for (int i = 0; i < n; ++i) {
        data[i] = i;
    }
    return data;
}

std::string formatDuration(double ms) {
    std::ostringstream oss;
    if (ms < 0.001) {
        oss << std::fixed << std::setprecision(2) << (ms * 1000000) << "ns";
    } else if (ms < 1.0) {
        oss << std::fixed << std::setprecision(2) << (ms * 1000) << "µs";
    } else if (ms < 1000.0) {
        oss << std::fixed << std::setprecision(2) << ms << "ms";
    } else {
        oss << std::fixed << std::setprecision(2) << (ms / 1000.0) << "s";
    }
    return oss.str();
}

std::string formatOps(double ops) {
    std::ostringstream oss;
    if (ops >= 1000000) {
        oss << std::fixed << std::setprecision(2) << (ops / 1000000) << "M ops/s";
    } else if (ops >= 1000) {
        oss << std::fixed << std::setprecision(2) << (ops / 1000) << "K ops/s";
    } else {
        oss << std::fixed << std::setprecision(2) << ops << " ops/s";
    }
    return oss.str();
}

std::string formatMemory(size_t bytes) {
    std::ostringstream oss;
    if (bytes == 0) {
        return "-";
    } else if (bytes < 1024) {
        oss << bytes << "B";
    } else if (bytes < 1024 * 1024) {
        oss << std::fixed << std::setprecision(2) << (double)bytes / 1024 << "KB";
    } else {
        oss << std::fixed << std::setprecision(2) << (double)bytes / (1024 * 1024) << "MB";
    }
    return oss.str();
}

std::string truncateString(const std::string& s, size_t maxLen) {
    if (s.length() <= maxLen) return s;
    return s.substr(0, maxLen - 2) + "..";
}

// ============================================================================
// BENCHMARK SUITE CLASS
// ============================================================================

class BenchmarkSuite {
private:
    std::vector<BenchmarkResult> results;
    std::vector<int> sizes;
    
public:
    BenchmarkSuite() : sizes({1000, 10000, 100000}) {}
    
    // ========================================================================
    // ARRAY BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkArrayInsertEnd(int n) {
        auto data = generateRandomData(n);
        MyArray arr;
        
        Timer timer;
        timer.start();
        for (int v : data) {
            arr.add_to_end(v);
        }
        double duration = timer.elapsedMs();
        
        return {"Insert End", "MyArray", n, duration, 
                (n / duration) * 1000, n * sizeof(int)};
    }
    
    BenchmarkResult benchmarkArrayInsertMiddle(int n) {
        MyArray arr;
        for (int i = 0; i < n / 10; ++i) {
            arr.add_to_end(i);
        }
        
        int insertCount = n / 10;
        Timer timer;
        timer.start();
        for (int i = 0; i < insertCount; ++i) {
            size_t idx = arr.get_length() / 2;
            arr.add_at_index(idx, i);
        }
        double duration = timer.elapsedMs();
        
        return {"Insert Middle", "MyArray", insertCount, duration,
                (insertCount / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkArrayRandomAccess(int n) {
        MyArray arr;
        for (int i = 0; i < n; ++i) {
            arr.add_to_end(i);
        }
        
        auto indices = generateRandomData(n);
        for (auto& idx : indices) {
            idx = idx % n;
        }
        
        Timer timer;
        timer.start();
        volatile int sum = 0; // Prevent optimization
        for (int idx : indices) {
            sum += arr.get_at_index(idx);
        }
        double duration = timer.elapsedMs();
        
        return {"Random Access", "MyArray", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkArrayRemove(int n) {
        MyArray arr;
        for (int i = 0; i < n; ++i) {
            arr.add_to_end(i);
        }
        
        int removeCount = n / 2;
        Timer timer;
        timer.start();
        for (int i = 0; i < removeCount; ++i) {
            arr.remove_at_index(0);
        }
        double duration = timer.elapsedMs();
        
        return {"Remove Front", "MyArray", removeCount, duration,
                (removeCount / duration) * 1000, 0};
    }
    
    // ========================================================================
    // SINGLY LINKED LIST BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkSLLPushFront(int n) {
        auto data = generateRandomData(n);
        SinglyLinkedList list;
        
        Timer timer;
        timer.start();
        for (int v : data) {
            list.push_front(v);
        }
        double duration = timer.elapsedMs();
        
        return {"Push Front", "SinglyLinkedList", n, duration,
                (n / duration) * 1000, n * sizeof(SNode)};
    }
    
    BenchmarkResult benchmarkSLLPushBack(int n) {
        auto data = generateRandomData(n);
        SinglyLinkedList list;
        
        Timer timer;
        timer.start();
        for (int v : data) {
            list.push_back(v);
        }
        double duration = timer.elapsedMs();
        
        return {"Push Back", "SinglyLinkedList", n, duration,
                (n / duration) * 1000, n * sizeof(SNode)};
    }
    
    BenchmarkResult benchmarkSLLFind(int n) {
        SinglyLinkedList list;
        for (int i = 0; i < n; ++i) {
            list.push_back(i);
        }
        
        int searchCount = 1000;
        auto targets = generateRandomData(searchCount);
        for (auto& t : targets) {
            t = t % (n * 2);
        }
        
        Timer timer;
        timer.start();
        for (int target : targets) {
            list.find(target);
        }
        double duration = timer.elapsedMs();
        
        return {"Find", "SinglyLinkedList", searchCount, duration,
                (searchCount / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkSLLPopFront(int n) {
        SinglyLinkedList list;
        for (int i = 0; i < n; ++i) {
            list.push_back(i);
        }
        
        Timer timer;
        timer.start();
        for (int i = 0; i < n; ++i) {
            list.pop_front();
        }
        double duration = timer.elapsedMs();
        
        return {"Pop Front", "SinglyLinkedList", n, duration,
                (n / duration) * 1000, 0};
    }
    
    // ========================================================================
    // DOUBLY LINKED LIST BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkDLLPushFront(int n) {
        auto data = generateRandomData(n);
        DoublyLinkedList list;
        
        Timer timer;
        timer.start();
        for (int v : data) {
            list.push_front(v);
        }
        double duration = timer.elapsedMs();
        
        return {"Push Front", "DoublyLinkedList", n, duration,
                (n / duration) * 1000, n * sizeof(DNode)};
    }
    
    BenchmarkResult benchmarkDLLPushBack(int n) {
        auto data = generateRandomData(n);
        DoublyLinkedList list;
        
        Timer timer;
        timer.start();
        for (int v : data) {
            list.push_back(v);
        }
        double duration = timer.elapsedMs();
        
        return {"Push Back", "DoublyLinkedList", n, duration,
                (n / duration) * 1000, n * sizeof(DNode)};
    }
    
    BenchmarkResult benchmarkDLLPopBack(int n) {
        DoublyLinkedList list;
        for (int i = 0; i < n; ++i) {
            list.push_back(i);
        }
        
        Timer timer;
        timer.start();
        for (int i = 0; i < n; ++i) {
            list.pop_back();
        }
        double duration = timer.elapsedMs();
        
        return {"Pop Back", "DoublyLinkedList", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkDLLFind(int n) {
        DoublyLinkedList list;
        for (int i = 0; i < n; ++i) {
            list.push_back(i);
        }
        
        int searchCount = 1000;
        auto targets = generateRandomData(searchCount);
        for (auto& t : targets) {
            t = t % (n * 2);
        }
        
        Timer timer;
        timer.start();
        for (int target : targets) {
            list.find(target);
        }
        double duration = timer.elapsedMs();
        
        return {"Find", "DoublyLinkedList", searchCount, duration,
                (searchCount / duration) * 1000, 0};
    }
    
    // ========================================================================
    // STACK BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkStackPush(int n) {
        auto data = generateRandomData(n);
        MyStack stack;
        
        Timer timer;
        timer.start();
        for (int v : data) {
            stack.push(v);
        }
        double duration = timer.elapsedMs();
        
        return {"Push", "Stack", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkStackPop(int n) {
        MyStack stack;
        for (int i = 0; i < n; ++i) {
            stack.push(i);
        }
        
        Timer timer;
        timer.start();
        for (int i = 0; i < n; ++i) {
            stack.pop();
        }
        double duration = timer.elapsedMs();
        
        return {"Pop", "Stack", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkStackPeek(int n) {
        MyStack stack;
        for (int i = 0; i < n; ++i) {
            stack.push(i);
        }
        
        Timer timer;
        timer.start();
        volatile int sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += stack.peek();
        }
        double duration = timer.elapsedMs();
        
        return {"Peek", "Stack", n, duration,
                (n / duration) * 1000, 0};
    }
    
    // ========================================================================
    // QUEUE BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkQueuePush(int n) {
        auto data = generateRandomData(n);
        MyQueue queue;
        
        Timer timer;
        timer.start();
        for (int v : data) {
            queue.push(v);
        }
        double duration = timer.elapsedMs();
        
        return {"Push", "Queue", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkQueuePop(int n) {
        MyQueue queue;
        for (int i = 0; i < n; ++i) {
            queue.push(i);
        }
        
        Timer timer;
        timer.start();
        for (int i = 0; i < n; ++i) {
            queue.pop();
        }
        double duration = timer.elapsedMs();
        
        return {"Pop", "Queue", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkQueuePeek(int n) {
        MyQueue queue;
        for (int i = 0; i < n; ++i) {
            queue.push(i);
        }
        
        Timer timer;
        timer.start();
        volatile int sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += queue.peek();
        }
        double duration = timer.elapsedMs();
        
        return {"Peek", "Queue", n, duration,
                (n / duration) * 1000, 0};
    }
    
    // ========================================================================
    // HASH TABLE (CHAINING) BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkHashChainInsert(int n) {
        auto data = generateRandomData(n);
        HashTableChain ht(n / 4);
        
        Timer timer;
        timer.start();
        for (int i = 0; i < n; ++i) {
            ht.insert(i, data[i]);
        }
        double duration = timer.elapsedMs();
        
        return {"Insert", "HashTableChain", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkHashChainGet(int n) {
        HashTableChain ht(n / 4);
        for (int i = 0; i < n; ++i) {
            ht.insert(i, i * 2);
        }
        
        auto keys = generateRandomData(n);
        for (auto& k : keys) {
            k = k % (n * 2);
        }
        
        Timer timer;
        timer.start();
        for (int key : keys) {
            ht.get(key);
        }
        double duration = timer.elapsedMs();
        
        return {"Get", "HashTableChain", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkHashChainRemove(int n) {
        HashTableChain ht(n / 4);
        for (int i = 0; i < n; ++i) {
            ht.insert(i, i * 2);
        }
        
        int removeCount = n / 2;
        Timer timer;
        timer.start();
        for (int i = 0; i < removeCount; ++i) {
            ht.remove(i);
        }
        double duration = timer.elapsedMs();
        
        return {"Remove", "HashTableChain", removeCount, duration,
                (removeCount / duration) * 1000, 0};
    }
    
    // ========================================================================
    // HASH TABLE (OPEN ADDRESSING) BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkHashOpenInsert(int n) {
        auto data = generateRandomData(n);
        HashTableOpen ht(n / 4);
        
        Timer timer;
        timer.start();
        for (int i = 0; i < n; ++i) {
            ht.insert(i, data[i]);
        }
        double duration = timer.elapsedMs();
        
        return {"Insert", "HashTableOpen", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkHashOpenGet(int n) {
        HashTableOpen ht(n / 4);
        for (int i = 0; i < n; ++i) {
            ht.insert(i, i * 2);
        }
        
        auto keys = generateRandomData(n);
        for (auto& k : keys) {
            k = k % (n * 2);
        }
        
        Timer timer;
        timer.start();
        for (int key : keys) {
            ht.get(key);
        }
        double duration = timer.elapsedMs();
        
        return {"Get", "HashTableOpen", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkHashOpenRemove(int n) {
        HashTableOpen ht(n / 4);
        for (int i = 0; i < n; ++i) {
            ht.insert(i, i * 2);
        }
        
        int removeCount = n / 2;
        Timer timer;
        timer.start();
        for (int i = 0; i < removeCount; ++i) {
            ht.remove(i);
        }
        double duration = timer.elapsedMs();
        
        return {"Remove", "HashTableOpen", removeCount, duration,
                (removeCount / duration) * 1000, 0};
    }
    
    // ========================================================================
    // BINTREE BENCHMARKS
    // ========================================================================
    
    BenchmarkResult benchmarkBINTreeInsertRandom(int n) {
        auto data = generateRandomData(n);
        BINTree tree;
        TCREATE(&tree);
        
        Timer timer;
        timer.start();
        for (int v : data) {
            TINSERT(&tree, v);
        }
        double duration = timer.elapsedMs();
        
        TDESTROY(&tree);
        return {"Insert Random", "BINTree", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkBINTreeInsertSequential(int n) {
        auto data = generateSequentialData(n);
        BINTree tree;
        TCREATE(&tree);
        
        Timer timer;
        timer.start();
        for (int v : data) {
            TINSERT(&tree, v);
        }
        double duration = timer.elapsedMs();
        
        TDESTROY(&tree);
        return {"Insert Sequential", "BINTree", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkBINTreeFind(int n) {
        BINTree tree;
        TCREATE(&tree);
        for (int i = 0; i < n; ++i) {
            TINSERT(&tree, i);
        }
        
        auto targets = generateRandomData(n);
        for (auto& t : targets) {
            t = t % (n * 2);
        }
        
        Timer timer;
        timer.start();
        for (int target : targets) {
            TIS_MEMBER(&tree, target);
        }
        double duration = timer.elapsedMs();
        
        TDESTROY(&tree);
        return {"Find", "BINTree", n, duration,
                (n / duration) * 1000, 0};
    }
    
    BenchmarkResult benchmarkBINTreeRemove(int n) {
        BINTree tree;
        TCREATE(&tree);
        for (int i = 0; i < n; ++i) {
            TINSERT(&tree, i);
        }
        
        int removeCount = n / 2;
        Timer timer;
        timer.start();
        for (int i = 0; i < removeCount; ++i) {
            TDEL(&tree, i);
        }
        double duration = timer.elapsedMs();
        
        TDESTROY(&tree);
        return {"Remove", "BINTree", removeCount, duration,
                (removeCount / duration) * 1000, 0};
    }
    
    // ========================================================================
    // SERIALIZATION BENCHMARKS
    // ========================================================================
    
    std::vector<BenchmarkResult> benchmarkSerialization(int n) {
        std::vector<BenchmarkResult> results;
        std::string tmpFile = "/tmp/bench_serialize.bin";
        
        // Array Serialization
        {
            MyArray arr;
            for (int i = 0; i < n; ++i) arr.add_to_end(i);
            
            Timer timer;
            timer.start();
            arr.serialize(tmpFile);
            double serDur = timer.elapsedMs();
            
            timer.start();
            arr.deserialize(tmpFile);
            double desDur = timer.elapsedMs();
            
            results.push_back({"Serialize", "MyArray", n, serDur, (n / serDur) * 1000, 0});
            results.push_back({"Deserialize", "MyArray", n, desDur, (n / desDur) * 1000, 0});
        }
        
        // SinglyLinkedList Serialization
        {
            SinglyLinkedList list;
            for (int i = 0; i < n; ++i) list.push_back(i);
            
            Timer timer;
            timer.start();
            list.serialize(tmpFile);
            double serDur = timer.elapsedMs();
            
            timer.start();
            list.deserialize(tmpFile);
            double desDur = timer.elapsedMs();
            
            results.push_back({"Serialize", "SinglyLinkedList", n, serDur, (n / serDur) * 1000, 0});
            results.push_back({"Deserialize", "SinglyLinkedList", n, desDur, (n / desDur) * 1000, 0});
        }
        
        // BINTree Serialization
        {
            BINTree tree;
            TCREATE(&tree);
            for (int i = 0; i < n; ++i) TINSERT(&tree, i);
            
            Timer timer;
            timer.start();
            TSERIALIZE(&tree, tmpFile);
            double serDur = timer.elapsedMs();
            
            timer.start();
            TDESERIALIZE(&tree, tmpFile);
            double desDur = timer.elapsedMs();
            
            TDESTROY(&tree);
            results.push_back({"Serialize", "BINTree", n, serDur, (n / serDur) * 1000, 0});
            results.push_back({"Deserialize", "BINTree", n, desDur, (n / desDur) * 1000, 0});
        }
        
        // HashTableChain Serialization
        {
            HashTableChain ht(n / 4);
            for (int i = 0; i < n; ++i) ht.insert(i, i * 2);
            
            Timer timer;
            timer.start();
            ht.serialize(tmpFile);
            double serDur = timer.elapsedMs();
            
            timer.start();
            ht.deserialize(tmpFile);
            double desDur = timer.elapsedMs();
            
            results.push_back({"Serialize", "HashTableChain", n, serDur, (n / serDur) * 1000, 0});
            results.push_back({"Deserialize", "HashTableChain", n, desDur, (n / desDur) * 1000, 0});
        }
        
        std::remove(tmpFile.c_str());
        return results;
    }
    
    // ========================================================================
    // BENCHMARK RUNNERS
    // ========================================================================
    
    std::vector<BenchmarkResult> runArrayBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running MyArray benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkArrayInsertEnd(size));
            results.push_back(benchmarkArrayRandomAccess(size));
        }
        
        int smallSize = sizes[0];
        std::cout << "   Testing insert/remove with " << smallSize << " elements...\n";
        results.push_back(benchmarkArrayInsertMiddle(smallSize));
        results.push_back(benchmarkArrayRemove(smallSize));
        
        return results;
    }
    
    std::vector<BenchmarkResult> runSLLBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running Singly Linked List benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkSLLPushFront(size));
            results.push_back(benchmarkSLLPushBack(size));
            results.push_back(benchmarkSLLPopFront(size));
        }
        
        int smallSize = sizes[0];
        std::cout << "   Testing find with " << smallSize << " elements...\n";
        results.push_back(benchmarkSLLFind(smallSize));
        
        return results;
    }
    
    std::vector<BenchmarkResult> runDLLBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running Doubly Linked List benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkDLLPushFront(size));
            results.push_back(benchmarkDLLPushBack(size));
            results.push_back(benchmarkDLLPopBack(size));
        }
        
        int smallSize = sizes[0];
        std::cout << "   Testing find with " << smallSize << " elements...\n";
        results.push_back(benchmarkDLLFind(smallSize));
        
        return results;
    }
    
    std::vector<BenchmarkResult> runStackBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running Stack benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkStackPush(size));
            results.push_back(benchmarkStackPop(size));
            results.push_back(benchmarkStackPeek(size));
        }
        
        return results;
    }
    
    std::vector<BenchmarkResult> runQueueBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running Queue benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkQueuePush(size));
            results.push_back(benchmarkQueuePop(size));
            results.push_back(benchmarkQueuePeek(size));
        }
        
        return results;
    }
    
    std::vector<BenchmarkResult> runHashChainBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running Hash Table (Chaining) benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkHashChainInsert(size));
            results.push_back(benchmarkHashChainGet(size));
            results.push_back(benchmarkHashChainRemove(size));
        }
        
        return results;
    }
    
    std::vector<BenchmarkResult> runHashOpenBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running Hash Table (Open Addressing) benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkHashOpenInsert(size));
            results.push_back(benchmarkHashOpenGet(size));
            results.push_back(benchmarkHashOpenRemove(size));
        }
        
        return results;
    }
    
    std::vector<BenchmarkResult> runBINTreeBenchmarks() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running BIN Tree benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            results.push_back(benchmarkBINTreeInsertRandom(size));
            results.push_back(benchmarkBINTreeInsertSequential(size));
            results.push_back(benchmarkBINTreeFind(size));
            results.push_back(benchmarkBINTreeRemove(size));
        }
        
        return results;
    }
    
    std::vector<BenchmarkResult> runAllBenchmarks() {
        std::vector<BenchmarkResult> results;
        auto r = runArrayBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        r = runSLLBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        r = runDLLBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        r = runStackBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        r = runQueueBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        r = runHashChainBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        r = runHashOpenBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        r = runBINTreeBenchmarks(); results.insert(results.end(), r.begin(), r.end());
        return results;
    }
    
    std::vector<BenchmarkResult> runSerializationComparison() {
        std::vector<BenchmarkResult> results;
        std::cout << "\n🔄 Running Serialization benchmarks...\n";
        
        for (int size : sizes) {
            std::cout << "   Testing with " << size << " elements...\n";
            auto r = benchmarkSerialization(size);
            results.insert(results.end(), r.begin(), r.end());
        }
        
        return results;
    }
    
    std::vector<BenchmarkResult> runSimilarOperationsComparison() {
        std::vector<BenchmarkResult> results;
        int size = 10000;
        
        std::cout << "\n🔄 Comparing similar operations across data structures...\n";
        std::cout << "   Using " << size << " elements for fair comparison...\n";
        std::cout << "   Testing push/insert operations...\n";
        
        results.push_back(benchmarkArrayInsertEnd(size));
        results.push_back(benchmarkSLLPushBack(size));
        results.push_back(benchmarkDLLPushBack(size));
        results.push_back(benchmarkStackPush(size));
        results.push_back(benchmarkQueuePush(size));
        results.push_back(benchmarkHashChainInsert(size));
        results.push_back(benchmarkHashOpenInsert(size));
        results.push_back(benchmarkBINTreeInsertRandom(size));
        
        return results;
    }
    
    std::vector<BenchmarkResult> runCustomSizeBenchmark(int size) {
        std::vector<int> oldSizes = sizes;
        sizes = {size};
        auto results = runAllBenchmarks();
        sizes = oldSizes;
        return results;
    }
    
    void setSizes(const std::vector<int>& newSizes) {
        sizes = newSizes;
    }
};

// ============================================================================
// PRINTING FUNCTIONS
// ============================================================================

void printHeader() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║          DATA STRUCTURES BENCHMARK SUITE (C++) - Interactive Edition         ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

void printMenu() {
    std::cout << "┌──────────────────────────────────────────────────────────────────────────────┐\n";
    std::cout << "│                              BENCHMARK MENU                                  │\n";
    std::cout << "├──────────────────────────────────────────────────────────────────────────────┤\n";
    std::cout << "│  1.  MyArray                      5.  Queue                                  │\n";
    std::cout << "│  2.  Singly Linked List           6.  Hash Table (Chaining)                  │\n";
    std::cout << "│  3.  Doubly Linked List           7.  Hash Table (Open Addressing)           │\n";
    std::cout << "│  4.  Stack                        8.  BIN Tree                               │\n";
    std::cout << "├──────────────────────────────────────────────────────────────────────────────┤\n";
    std::cout << "│  9.  Run ALL Benchmarks          10.  Serialization Comparison               │\n";
    std::cout << "│ 11.  Compare Similar Operations  12.  Custom Size Benchmark                  │\n";
    std::cout << "├──────────────────────────────────────────────────────────────────────────────┤\n";
    std::cout << "│  0.  Exit                                                                    │\n";
    std::cout << "└──────────────────────────────────────────────────────────────────────────────┘\n";
    std::cout << "\nEnter choice: ";
}

void printResults(const std::vector<BenchmarkResult>& results) {
    if (results.empty()) {
        std::cout << "No results to display.\n";
        return;
    }
    
    std::cout << "\n";
    std::cout << "┌────────────────────┬──────────────────┬────────────┬──────────────┬──────────────┬────────────┐\n";
    std::cout << "│ Data Structure     │ Operation        │ Elements   │ Duration     │ Ops/Second   │ Memory     │\n";
    std::cout << "├────────────────────┼──────────────────┼────────────┼──────────────┼──────────────┼────────────┤\n";
    
    for (const auto& r : results) {
        std::cout << "│ " << std::left << std::setw(18) << truncateString(r.dataStructure, 18)
                  << " │ " << std::setw(16) << truncateString(r.operation, 16)
                  << " │ " << std::right << std::setw(10) << r.numElements
                  << " │ " << std::setw(12) << formatDuration(r.durationMs)
                  << " │ " << std::setw(12) << formatOps(r.opsPerSecond)
                  << " │ " << std::setw(10) << formatMemory(r.memoryUsed)
                  << " │\n";
    }
    
    std::cout << "└────────────────────┴──────────────────┴────────────┴──────────────┴──────────────┴────────────┘\n";
}

void printComparisonTable(const std::vector<BenchmarkResult>& results, const std::string& operation) {
    std::cout << "\n╔══════════════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║  COMPARISON: " << std::left << std::setw(64) << operation << " ║\n";
    std::cout << "╠══════════════════════════════════════════════════════════════════════════════╣\n";
    
    // Find all results that match the operation
    std::vector<BenchmarkResult> matched;
    for (const auto& r : results) {
        std::string opLower = r.operation;
        std::string targetLower = operation;
        std::transform(opLower.begin(), opLower.end(), opLower.begin(), ::tolower);
        std::transform(targetLower.begin(), targetLower.end(), targetLower.begin(), ::tolower);
        
        if (opLower.find(targetLower) != std::string::npos) {
            matched.push_back(r);
        }
    }
    
    if (!matched.empty()) {
        std::cout << "║  Size: " << std::left << std::setw(71) << matched[0].numElements << " ║\n";
        std::cout << "╟──────────────────────────────────────────────────────────────────────────────╢\n";
        
        for (const auto& r : matched) {
            std::cout << "║  " << std::left << std::setw(20) << r.dataStructure
                      << " │ " << std::setw(12) << formatDuration(r.durationMs)
                      << " │ " << std::setw(15) << formatOps(r.opsPerSecond)
                      << "                    ║\n";
        }
        std::cout << "╟──────────────────────────────────────────────────────────────────────────────╢\n";
    }
    
    std::cout << "╚══════════════════════════════════════════════════════════════════════════════╝\n";
}

// ============================================================================
// MAIN
// ============================================================================

int main() {
    BenchmarkSuite bs;
    
    printHeader();
    
    while (true) {
        printMenu();
        
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        std::vector<BenchmarkResult> results;
        
        switch (choice) {
            case 0:
                std::cout << "\n👋 Goodbye! Thanks for benchmarking!\n";
                return 0;
            case 1:
                results = bs.runArrayBenchmarks();
                break;
            case 2:
                results = bs.runSLLBenchmarks();
                break;
            case 3:
                results = bs.runDLLBenchmarks();
                break;
            case 4:
                results = bs.runStackBenchmarks();
                break;
            case 5:
                results = bs.runQueueBenchmarks();
                break;
            case 6:
                results = bs.runHashChainBenchmarks();
                break;
            case 7:
                results = bs.runHashOpenBenchmarks();
                break;
            case 8:
                results = bs.runBINTreeBenchmarks();
                break;
            case 9:
                results = bs.runAllBenchmarks();
                break;
            case 10:
                results = bs.runSerializationComparison();
                break;
            case 11:
                results = bs.runSimilarOperationsComparison();
                printResults(results);
                std::cout << "\n📊 Performance Summary:\n";
                printComparisonTable(results, "push");
                printComparisonTable(results, "insert");
                std::cout << "\nPress Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                continue;
            case 12: {
                std::cout << "Enter custom size (e.g., 50000): ";
                int customSize;
                if (!(std::cin >> customSize) || customSize <= 0) {
                    std::cout << "Invalid size. Using default 10000.\n";
                    customSize = 10000;
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                }
                results = bs.runCustomSizeBenchmark(customSize);
                break;
            }
            default:
                std::cout << "Invalid choice. Please try again.\n";
                continue;
        }
        
        if (!results.empty()) {
            printResults(results);
        }
        
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
    
    return 0;
}
