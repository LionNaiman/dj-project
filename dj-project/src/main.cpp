#include <iostream>
#include <memory>
#include <vector>

#include "AudioTrack.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include "Playlist.h"

#include "DJSession.h"
#include "DJLibraryService.h"
#include "DJControllerService.h"
#include "MixingEngineService.h"
#include "PointerWrapper.h"

bool del = false; 
void demo_playlist_memory_management() {
    
    std::cout << "\n======== PLAYLIST MEMORY MANAGEMENT DEMO ========" << std::endl;
    std::cout << "Testing playlist memory management..." << std::endl;

    
    std::cout << "Creating tracks..." << std::endl;
    AudioTrack* mp3 = new MP3Track("Sunset Lover", {"Petit Biscuit"}, 180, 120, 320);
    AudioTrack* wav = new WAVTrack("Strobe", {"Deadmau5"}, 645, 128, 44100, 16);

    
    std::cout << "Creating playlist..." << std::endl;
    Playlist* my_playlist = new Playlist("Chill House Mix");

    my_playlist->add_track(mp3);
    my_playlist->add_track(wav);
    my_playlist->display();

    
    std::cout << "Removing track..." << std::endl;
    my_playlist->remove_track("Strobe");
    my_playlist->display();

    std::cout << "Cleaning up..." << std::endl;
    delete my_playlist;  
    if(del){
        delete mp3;          
        delete wav;          
    }

    std::cout << "Playlist memory management demo complete.\n" << std::endl;
}

void demo_rule_of_five() {
    std::cout << "\n======== RULE OF FIVE DEMO ========" << std::endl;
    std::cout << "Testing AudioTrack copy and move operations..." << std::endl;

    try {
        
        std::cout << "Testing copy constructor..." << std::endl;
        MP3Track original("Original Track", {"Test Artist"}, 200, 128, 256);
        MP3Track copied = original;  

        std::cout << "Original: " << original.get_title() << std::endl;
        std::cout << "Copied: " << copied.get_title() << std::endl;

        
        std::cout << "\nTesting copy assignment..." << std::endl;
        MP3Track assigned("Temporary Track", {"Temp Artist"}, 100, 120, 128);
        assigned = original;  

        std::cout << "Assigned: " << assigned.get_title() << std::endl;

        
        std::cout << "\nTesting move constructor..." << std::endl;
        MP3Track moved = std::move(original);  

        std::cout << "Moved: " << moved.get_title() << std::endl;

        std::cout << "Rule of Five demo complete!\n" << std::endl;

    } catch (const std::exception& e) {
        std::cout << "❌ Exception caught: " << e.what() << std::endl;
        std::cout << "Rule of Five demo ended with an exception.\n" << std::endl;
    }
}

void demo_pointer_wrapper() {
    std::cout << "\n======== POINTER WRAPPER DEMO ========" << std::endl;
    std::cout << "Testing PointerWrapper behavior..." << std::endl;

    try {
        
        std::cout << "Testing DJUniquePtr construction..." << std::endl;
        PointerWrapper<MP3Track> smart_track(new MP3Track("Smart Track", {"AI Artist"}, 240, 130, 320));

        
        std::cout << "\nTesting access operators..." << std::endl;
        if (smart_track) {
            std::cout << "Smart pointer contains: " << smart_track->get_title() << std::endl;
            std::cout << "BPM: " << (*smart_track).get_bpm() << std::endl;
        }

        
        std::cout << "\nTesting move operations..." << std::endl;
        PointerWrapper<MP3Track> moved_track = std::move(smart_track);
        std::cout << "Original pointer after move: " << (smart_track ? "still valid" : "null") << std::endl;
        std::cout << "Moved pointer: " << (moved_track ? "valid" : "null") << std::endl;

        
        std::cout << "\nTesting reset..." << std::endl;
        moved_track.reset(new MP3Track("Reset Track", {"Reset Artist"}, 180, 125, 256));

        
        std::cout << "\nTesting release..." << std::endl;
        MP3Track* raw_ptr = moved_track.release();
        std::cout << "Released pointer: " << (raw_ptr ? raw_ptr->get_title() : "null") << std::endl;

        
        delete raw_ptr;

        std::cout << "PointerWrapper demo complete!\n" << std::endl;

    } catch (const std::exception& e) {
        std::cout << "❌ Exception caught: " << e.what() << std::endl;
        std::cout << "PointerWrapper demo ended with an exception.\n" << std::endl;
    }
}

void demonstrate_polymorphism() {
    std::cout << "\n======== POLYMORPHISM DEMONSTRATION ========" << std::endl;
    std::cout << "Showing virtual function calls with different track types...\n" << std::endl;

    
    std::vector<std::unique_ptr<AudioTrack>> tracks;
    tracks.push_back(std::unique_ptr<AudioTrack>(new MP3Track("MP3 Example", {"Artist 1"}, 200, 128, 320)));
    tracks.push_back(std::unique_ptr<AudioTrack>(new WAVTrack("WAV Example", {"Artist 2"}, 180, 130, 44100, 16)));

    
    for (auto& track : tracks) {
        std::cout << "Track: " << track->get_title() << std::endl;
        track->load();                    
        track->analyze_beatgrid();        
        std::cout << "Quality: " << track->get_quality_score() << std::endl;  

        
        auto cloned = track->clone();
        if (cloned) {
            std::cout << "Cloned: " << cloned->get_title() << std::endl;
        }
        std::cout << std::endl;
    }
    
}
void demo_system_components() {
    std::cout << "\n======== SYSTEM COMPONENTS DEMO ========" << std::endl;
    
    
    std::cout << "Testing LRU Cache Logic..." << std::endl;
    LRUCache cache(3);
    
    
    
    PointerWrapper<AudioTrack> t1(new MP3Track("Track 1", std::vector<std::string>{"A"}, 100, 120, 320));
    PointerWrapper<AudioTrack> t2(new MP3Track("Track 2", std::vector<std::string>{"A"}, 100, 120, 320));
    PointerWrapper<AudioTrack> t3(new MP3Track("Track 3", std::vector<std::string>{"A"}, 100, 120, 320));
    PointerWrapper<AudioTrack> t4(new MP3Track("Track 4", std::vector<std::string>{"A"}, 100, 120, 320));

    
    cache.put(std::move(t1));
    cache.put(std::move(t2));
    cache.put(std::move(t3));
    
    std::cout << "Cache full (3/3). Contains T1, T2, T3? " 
              << (cache.contains("Track 1") && cache.contains("Track 2") && cache.contains("Track 3")) 
              << " (Should be 1)" << std::endl;

    
    cache.get("Track 1");
    std::cout << "Accessed Track 1 (made it MRU)." << std::endl;

    
    
    bool evicted = cache.put(std::move(t4));
    
    std::cout << "Inserted Track 4. Eviction occurred? " << evicted << " (Should be 1)" << std::endl;
    std::cout << "Is Track 2 gone? " << !cache.contains("Track 2") << " (Should be 1)" << std::endl;
    std::cout << "Is Track 1 still there? " << cache.contains("Track 1") << " (Should be 1)" << std::endl;

    
    std::cout << "\nTesting Mixing Engine BPM Logic..." << std::endl;
    MixingEngineService mixer;
    mixer.set_bpm_tolerance(10);
    mixer.set_auto_sync(true);

    
    PointerWrapper<AudioTrack> track_base(new MP3Track("Base", std::vector<std::string>{"A"}, 100, 120, 320));
    PointerWrapper<AudioTrack> track_ok(new MP3Track("OK Mix", std::vector<std::string>{"A"}, 100, 125, 320));
    PointerWrapper<AudioTrack> track_bad(new MP3Track("Bad Mix", std::vector<std::string>{"A"}, 100, 140, 320));
    
    
    mixer.loadTrackToDeck(*track_base);

    
    std::cout << "Can mix 125 BPM with 120 BPM (Tolerance 10)? " 
              << mixer.can_mix_tracks(track_ok) << " (Should be 1)" << std::endl;

    
    std::cout << "Can mix 140 BPM with 120 BPM (Tolerance 10)? " 
              << mixer.can_mix_tracks(track_bad) << " (Should be 0)" << std::endl;

    
    std::cout << "Syncing BPM for 'OK Mix' (Original: 125)..." << std::endl;
    mixer.sync_bpm(track_ok);
    std::cout << "New BPM: " << track_ok->get_bpm() << " (Expected: 122)" << std::endl; 

    std::cout << "System components demo complete!\n" << std::endl;
}

int main(int argc, char* argv[]) {    
    

    bool run_software = false;
    bool play_all = false;
    if (argc > 1 && std::string(argv[1]) == "-I") {
        run_software = true;
    }

    if (argc > 2 && std::string(argv[2]) == "-A") {
        play_all = true;
    }

    if (run_software) {
        std::cout << "\n============= RUNNING INTERACTIVE SOFTWARE =============" << std::endl;
        DJSession live_session("Interactive Session", play_all);
        live_session.simulate_dj_performance();
        std::cout << "============= INTERACTIVE SESSION ENDED =============\n" << std::endl;
    } else {
        std::cout << "==================================================" << std::endl;
        std::cout << "    DJ TRACK SESSION MANAGER - TEST PROGRAM" << std::endl;
        std::cout << "==================================================" << std::endl;
        std::cout << "This program demonstrates the DJ track session manager." << std::endl;
        std::cout << "Core components include playlists, track types, caching, and mixing logic." << std::endl;
        std::cout << "==================================================" << std::endl;
        
        
        demo_playlist_memory_management();
        demo_rule_of_five();
        demo_pointer_wrapper();
        demonstrate_polymorphism();
        demo_system_components();
        std::cout << "\nRun with ./bin/dj_manager -I to start the interactive session.\n" << std::endl;
    }
    return 0;
}