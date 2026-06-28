#include "LRUCache.hpp"

#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>

void test_basic_logic() {
    LRUCache<int, int> cache(2);

    cache.put(1, 10);
    cache.put(2, 20);

    assert(cache.get(1).value() == 10);

    cache.put(3, 30);
    assert(!cache.get(2).has_value());
    assert(cache.get(1).value() == 10);
    assert(cache.get(3).value() == 30);

    cache.put(4, 40);
    assert(!cache.get(1).has_value());
    assert(cache.get(3).value() == 30);
    assert(cache.get(4).value() == 40);
    assert(cache.size() == 2);

    cache.put(3, 300);
    assert(cache.get(3).value() == 300);

    cache.put(5, 50);
    assert(!cache.get(4).has_value());
    assert(cache.get(3).value() == 300);
    assert(cache.get(5).value() == 50);
    assert(cache.size() == 2);

    bool threw = false;
    try {
        LRUCache<int, int> invalid(0);
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    std::cout << "Basic logic test passed\n";
}

void test_concurrency() {
    constexpr int capacity = 1000;
    constexpr int thread_count = 20;
    constexpr int operations_per_thread = 50000;

    LRUCache<int, int> cache(capacity);
    std::vector<std::thread> threads;
    threads.reserve(thread_count);

    for (int thread_id = 0; thread_id < thread_count; ++thread_id) {
        threads.emplace_back([thread_id, &cache]() {
            for (int i = 0; i < operations_per_thread; ++i) {
                int key = (thread_id * operations_per_thread + i) % 2000;
                cache.put(key, i);
                cache.get(key);
                cache.get((key + 1) % 2000);
            }
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    assert(cache.size() <= capacity);
    std::cout << "20-thread concurrency test passed\n";
}

void benchmark() {
    LRUCache<int, int> cache(1000);
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < 10'000'000; ++i) {
        cache.put(i % 1000, i);
        cache.get(i % 1000);
    }
    auto end = std::chrono::steady_clock::now();
    double secs = std::chrono::duration<double>(end - start).count();
    std::cout << (20'000'000 / secs / 1e6) << " M ops/sec\n";
}

int main() {
    test_basic_logic();
    test_concurrency();
    benchmark();

    return 0;
}
