#ifndef MIXINGENGINESERVICE_H
#define MIXINGENGINESERVICE_H

#include "AudioTrack.h"
#include <string>

class MixingEngineService {
private:
    AudioTrack* decks[2];
    size_t active_deck;
    bool auto_sync;
    int bpm_tolerance;
public:
    MixingEngineService();
    ~MixingEngineService();

    

    int loadTrackToDeck(const AudioTrack& track);

    
    void displayDeckStatus() const;

    

    bool can_mix_tracks(const PointerWrapper<AudioTrack>& track) const;

    

    void sync_bpm(const PointerWrapper<AudioTrack>& track) const;

    

    void set_auto_sync(bool enabled) {
        auto_sync = enabled;
    }

    

    void set_bpm_tolerance(int tolerance) {
        bpm_tolerance = tolerance;
    }

};

#endif 
