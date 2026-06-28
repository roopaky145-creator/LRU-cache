# LRU Cache

A compact C++17 implementation of a thread-safe Least Recently Used cache.

## Architecture

The cache combines two standard-library containers:

- `std::list<std::pair<K, V>>` stores entries in recency order, with the newest entry at the front.
- `std::unordered_map<K, list::iterator>` provides O(1) lookup into the list.

On a cache hit, `std::list::splice` moves the accessed node to the front in O(1) time without invalidating the iterator stored in the map. On eviction, the cache erases the key by referencing the oldest list node directly before popping it:

```cpp
cache_.erase(items_.back().first);
items_.pop_back();
```

All public operations use an exclusive `std::mutex` lock. A strict LRU `get` mutates recency order, so reads are structural writes and cannot safely use shared locking.

## Build and Test

ThreadSanitizer correctness build:

```bash
mkdir build
cd build
cmake ..
make
./lru_test
```

The sanitizer run validates functional behavior and stresses the cache with 20 concurrent threads. Any benchmark number printed during this run includes ThreadSanitizer overhead and should not be used as a performance metric.

## Benchmark

Build separately without ThreadSanitizer for the CV-ready throughput number:

```bash
g++ -std=c++17 -O2 -pthread main.cpp -o lru_bench
./lru_bench
```

The benchmark runs 10 million `put` plus `get` pairs on a cache of size 1000 and prints throughput in millions of operations per second.

## Interview Pitch

- **Architecture:** I built a strict LRU cache using a doubly-linked list for recency and an unordered map for O(1) lookups.
- **Zero-copy eviction:** I pass the key by reference directly from the back of the list to the map's erase function before popping the list node.
- **Recency updates:** I use `std::list::splice`, which reroutes list pointers in O(1) time without invalidating the iterator stored in the map.
- **Thread safety:** I use a single exclusive mutex because `get` mutates list order in a strict LRU cache.
- **Validation:** Functional tests prove eviction order, and a 20-thread test under ThreadSanitizer validates absence of data races.
