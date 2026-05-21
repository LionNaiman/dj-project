#pragma once

#include "DJLibraryService.h"
#include "DJControllerService.h"
#include "MixingEngineService.h"
#include "SessionFileParser.h"
#include "ConfigurationManager.h"
#include <string>
#include <vector>

struct ControllerStats {
    size_t tracks_in_controller;      
    size_t total_tracks_processed;    
    size_t memory_slots_used;         
    size_t tracks_evicted;            
    
    ControllerStats() : tracks_in_controller(0), total_tracks_processed(0), 
                       memory_slots_used(0), tracks_evicted(0) {}
};

class DJSession {
private:
    
    std::string session_name;

    
    DJLibraryService library_service;
    DJControllerService controller_service;
    MixingEngineService mixing_service;
    
    
    ConfigurationManager config_manager;
    SessionConfig session_config;
    std::vector<std::string> track_titles;
    bool play_all;
    
    struct SessionStats {
        size_t tracks_processed = 0;
        size_t cache_hits = 0;
        size_t cache_misses = 0;
        size_t cache_evictions = 0;
        size_t deck_loads_a = 0;
        size_t deck_loads_b = 0;
        size_t transitions = 0;
        size_t errors = 0;
    } stats;

public:
    

    

    DJSession(const std::string& name = "DJ Session", bool play_all = false);

    

    ~DJSession();

    

    

    bool load_playlist(const std::string& playlist_name);

    

    int load_track_to_controller(const std::string& track_name);

    

    bool load_track_to_mixer_deck(const std::string& track_title);

    

    void simulate_dj_performance();

    

    const std::string& get_session_name() const { return session_name; }

    

private:
    
    
    

    bool load_configuration();
    
    

    std::string display_playlist_menu_from_config();
    

    void print_session_summary() const;
};