#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}

int DJControllerService::loadTrackToCache(AudioTrack& track) {
    
    if(cache.contains(track.get_title())){
        cache.get(track.get_title());
        return 1;
    }
    else{
        PointerWrapper<AudioTrack> clone = track.clone();
        if(clone.get()==nullptr){
            std::cout<< "[DJControllerService] Error: Track cloning failed for" << track.get_title()<<std::endl;
            return 0;
        }
        AudioTrack* raw_clone = clone.release();
        raw_clone->load();
        raw_clone->analyze_beatgrid();
        PointerWrapper<AudioTrack> rewarp(raw_clone);
        if(cache.put(std::move(rewarp))){
            return -1;
        }
        else{
            return 0;
        }

    }
    return 0; 
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}

void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) {
    
    AudioTrack* track_poiter= cache.get(track_title);
    if(track_poiter!=nullptr){
        return track_poiter;
    }
    else{
    return nullptr;
    } 
}
