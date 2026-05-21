#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "AudioTrack.h"
#include <string>
#include <vector>

struct PlaylistNode {
    AudioTrack* track; 
    PlaylistNode* next;

    PlaylistNode(AudioTrack* t) : track(t), next(nullptr) {}
    ~PlaylistNode() = default;
};

class Playlist {
private:
    PlaylistNode* head;
    std::string playlist_name;
    int track_count;

public:
    

    Playlist(const std::string& name="");

    

    ~Playlist();

    
    Playlist(const Playlist& other);
    
    Playlist& operator=(const Playlist& other);

    

    void add_track(AudioTrack* track);

    

    void remove_track(const std::string& title);

    

    void display() const;

    

    int get_track_count() const { return track_count; }
    const std::string& get_name() const { return playlist_name; }

    

    AudioTrack* find_track(const std::string& title) const;

    

    bool is_empty() const { return head == nullptr; }

    

    int get_total_duration() const;

    

    std::vector<AudioTrack*> getTracks() const;

};

#endif 