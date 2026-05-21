#include "MixingEngineService.h"
#include <iostream>
#include <memory>

MixingEngineService::MixingEngineService()
    : decks(), active_deck(1), auto_sync(false), bpm_tolerance(0)
{
    
    decks [0] = nullptr;
    decks [1] = nullptr;
    auto_sync = false;
    bpm_tolerance=0;
    std::cout << "[MixingEngineService] Initialized with 2 empty decks." <<std::endl;
    
}

MixingEngineService::~MixingEngineService() {
    
    std::cout<< "[MixingEngineService] Cleaning up decks...." <<std::endl;
    for(int i=0;i<2;i=i+1){
        if(decks[i]!=nullptr){
            delete decks[i];
            decks[i]=nullptr;
        }
    }
}

int MixingEngineService::loadTrackToDeck(const AudioTrack& track) {
    
    std::cout<< "=== Loading Track to Deck ===\n";
    PointerWrapper<AudioTrack> new_clone= track.clone();
    if(new_clone.get()==nullptr){
        std::cout<< "[ERROR] Track: "<<track.get_title()<<"failed to clone" << std::endl;
        return-1;
    }
    size_t traget_deck= 1-active_deck;
    std::cout<<"[Deck Switch] Target deck: "<< traget_deck<<std::endl;
    if(decks[traget_deck]!=nullptr){
        delete decks[traget_deck];
        decks[traget_deck]=nullptr;
    }
    new_clone.get()->load();
    new_clone.get()->analyze_beatgrid();
    if(decks[active_deck]!=nullptr && auto_sync){
        if(!can_mix_tracks(new_clone)){
            sync_bpm(new_clone);

             }
        }
        AudioTrack* raw_pointer = new_clone.release();
        decks[traget_deck] = raw_pointer;
        std::cout<<"[Load Complete]"<< raw_pointer->get_title()<< " is now loaded on deck" << traget_deck<<std::endl;
        if(decks[active_deck]!=nullptr){
            std::cout<<"[Unload] Unloading previous deck" << active_deck << "("<<decks[active_deck]->get_title()<<")"<<std::endl;
            delete decks[active_deck];
            decks[active_deck]=nullptr;
        }
        active_deck=traget_deck;
        std::cout<<"[Active Deck] Switched to deck"<< traget_deck<<std::endl;
         
        
        return traget_deck; 
        
    }

    

void MixingEngineService::displayDeckStatus() const {
    std::cout << "\n=== Deck Status ===\n";
    for (size_t i = 0; i < 2; ++i) {
        if (decks[i])
            std::cout << "Deck " << i << ": " << decks[i]->get_title() << "\n";
        else
            std::cout << "Deck " << i << ": [EMPTY]\n";
    }
    std::cout << "Active Deck: " << active_deck << "\n";
    std::cout << "===================\n";
}

bool MixingEngineService::can_mix_tracks(const PointerWrapper<AudioTrack>& track) const {
    
    if(decks[active_deck]==nullptr){
        return false;
    }
    if(track.get()==nullptr){
        return false;
    }
    int ative_deckBPM=decks[active_deck]->get_bpm();
    int track_BPM= track.get()->get_bpm();
    int aboulute_bpm= track_BPM-ative_deckBPM;
    if(aboulute_bpm<0){
        aboulute_bpm=-(aboulute_bpm);
    }
    if(aboulute_bpm<=bpm_tolerance){
        return true;
    }

    return false; 
}

void MixingEngineService::sync_bpm(const PointerWrapper<AudioTrack>& track) const {
    
    if( decks[active_deck]==nullptr || track.get()==nullptr){
        return;
    }
    int track_bpm=track.get()->get_bpm();
    int deck_bpm=decks[active_deck]->get_bpm();
    int avg_bpm=(track_bpm+deck_bpm)/2;
    track.get()->bpm_set(avg_bpm);
    std::cout<<"[Sync BPM] Syncing BPM from "<< track_bpm<<"to"<<avg_bpm<<std::endl;
    
}
