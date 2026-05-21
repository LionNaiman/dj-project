#ifndef DJCONTROLLERSERVICE_H
#define DJCONTROLLERSERVICE_H

#include "LRUCache.h"
#include "CacheSlot.h"
#include "PointerWrapper.h"
#include <string>

class DJControllerService {
public:
    
    explicit DJControllerService(size_t cache_size = 8);

    
    
    
    int loadTrackToCache(AudioTrack& track);

    
    
    void displayCacheStatus() const; 

    

    void set_cache_size(size_t new_size);
    

    AudioTrack* getTrackFromCache(const std::string& track_title);

private:
    LRUCache cache;
};

#endif 
