#pragma once

#include "AudioTrack.h"
#include "PointerWrapper.h"
#include <cstddef>
#include <cstdint>

class CacheSlot {
private:
    PointerWrapper<AudioTrack> track;    
    uint64_t last_access_time;           
    bool occupied;                       

public:
    

    CacheSlot();
    
    

    void store(PointerWrapper<AudioTrack> track_ptr, uint64_t access_time);
    
    

    AudioTrack* access(uint64_t access_time);
    
    

    void clear();
    
    

    bool isOccupied() const { return occupied; }
    
    

    uint64_t getLastAccessTime() const { return last_access_time; }
    
    

    AudioTrack* getTrack() const { return track.get(); }
};