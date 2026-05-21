#ifndef DJLIBRARYSERVICE_H
#define DJLIBRARYSERVICE_H

#include "Playlist.h"
#include "AudioTrack.h"
#include "SessionFileParser.h"
#include <vector>
#include <string>

class DJLibraryService {
public:
    DJLibraryService(const Playlist& playlist);
    DJLibraryService(): playlist(), library(){}

    

    void buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks);

    ~DJLibraryService(); 
    

    

    void loadPlaylistFromIndices(const std::string& playlist_name, const std::vector<int>& track_indices);

    
    Playlist& getPlaylist();

    
    void displayLibrary() const;

    

    AudioTrack* findTrack(const std::string& track_title);

    

    std::vector<std::string> getTrackTitles() const;

private:
    Playlist playlist;
    std::vector<AudioTrack*> library;  
};

#endif 
