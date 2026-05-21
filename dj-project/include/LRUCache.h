#pragma once

#include "CacheSlot.h"
#include "AudioTrack.h"
#include "PointerWrapper.h"
#include <vector>
#include <cstddef>
#include <cstdint>
#include <string>

class LRUCache {
private:
    std::vector<CacheSlot> slots;
    size_t max_size;
    uint64_t access_counter;

public:
    

    explicit LRUCache(size_t capacity);
    
    

    bool contains(const std::string& track_id) const;
    
    

    AudioTrack* get(const std::string& track_id);
    
    

    bool put(PointerWrapper<AudioTrack> track);
    
    

    bool evictLRU();
    
    

    size_t size() const;
    
    

    size_t capacity() const { return max_size; }
    
    

    bool isFull() const { return size() >= max_size; }
    
    

    void clear();
    
    

    void displayStatus() const;
    

    void set_capacity(size_t capacity);
private:
    

    size_t findSlot(const std::string& track_id) const;
    
    

    size_t findLRUSlot() const;
    
    

    size_t findEmptySlot() const;
};