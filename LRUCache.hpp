#ifndef LRU_CACHE_HPP
#define LRU_CACHE_HPP

#include <list>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <utility>

template <typename K, typename V>
class LRUCache {
private:
    size_t capacity_;

    // The doubly-linked list tracks recency. Front = newest, Back = oldest.
    using ListType = std::list<std::pair<K, V>>;
    ListType items_;

    // Map stores iterators pointing directly to list nodes for O(1) access.
    using MapType = std::unordered_map<K, typename ListType::iterator>;
    MapType cache_;

    // Reads mutate recency order, so all operations take the exclusive lock.
    mutable std::mutex mtx_;

public:
    explicit LRUCache(size_t capacity) : capacity_(capacity) {
        if (capacity_ == 0) {
            throw std::invalid_argument("Capacity must be greater than 0");
        }
    }

    std::optional<V> get(const K& key) {
        std::unique_lock<std::mutex> lock(mtx_);

        auto it = cache_.find(key);
        if (it == cache_.end()) {
            return std::nullopt;
        }

        items_.splice(items_.begin(), items_, it->second);
        return it->second->second;
    }

    void put(const K& key, const V& value) {
        std::unique_lock<std::mutex> lock(mtx_);

        auto it = cache_.find(key);
        if (it != cache_.end()) {
            it->second->second = value;
            items_.splice(items_.begin(), items_, it->second);
            return;
        }

        if (cache_.size() == capacity_) {
            cache_.erase(items_.back().first);
            items_.pop_back();
        }

        items_.emplace_front(key, value);
        cache_[key] = items_.begin();
    }

    size_t size() const {
        std::unique_lock<std::mutex> lock(mtx_);
        return cache_.size();
    }
};

#endif // LRU_CACHE_HPP
