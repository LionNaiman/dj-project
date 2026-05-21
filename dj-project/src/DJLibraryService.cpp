#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>

DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist) {}

void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    
    for(SessionConfig::TrackInfo track_data:library_tracks){
        AudioTrack* track = nullptr;
           if(track_data.type=="MP3"){
            track= new MP3Track(track_data.title,track_data.artists,track_data.duration_seconds,track_data.bpm,track_data.extra_param1,track_data.extra_param2);
            library.push_back(track);
           }
           if(track_data.type=="WAV"){
            track=new WAVTrack(track_data.title,track_data.artists,track_data.duration_seconds,track_data.bpm,track_data.extra_param1,track_data.extra_param2);
            library.push_back(track);
           }
        }
        std::cout<<"[INFO] Track library built: "<<library.size()<< "tracks loaded"<<std::endl;
    }  
    
    DJLibraryService::~DJLibraryService(){
        for(AudioTrack* tracks : library){
            delete tracks;
        }
    }

void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

Playlist& DJLibraryService::getPlaylist() {
    
    return playlist;
}

AudioTrack* DJLibraryService::findTrack(const std::string& track_title) {
    
    AudioTrack* track=playlist.find_track(track_title);
    if(track!=nullptr){
        return track;
    }
    return nullptr; 
}

void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, 
                                               const std::vector<int>& track_indices) {
    
    std::cout<<"[INFO] Loading playlist:  "<< playlist_name << std::endl;
    playlist = Playlist(playlist_name);
    for(int index:track_indices){
        if(index-1>=library.size() || index-1<0){
           std::cout<<"[WARNING] Invalid track index:  " <<index<< std::endl;
           continue;
        }
        else{
            AudioTrack* track = library[index-1];
            PointerWrapper<AudioTrack> clone= track->clone();
            AudioTrack* clone_unwrapped= clone.release();
            if(clone_unwrapped==nullptr){
                std::cout<<"[ERROR] pointer is null";
                continue;

            }
            clone_unwrapped->load();
            clone_unwrapped->analyze_beatgrid();
            playlist.add_track(clone_unwrapped);
            std::cout<<"Added ’"<<clone_unwrapped->get_title()<<"’ to playlist ’"<<playlist_name<<std::endl;
        }
    }
            std::cout<<"[INFO] Playlist loaded:  "<<playlist_name<<"("<<playlist.get_track_count()<<" tracks)"<<std::endl;
}

std::vector<std::string> DJLibraryService::getTrackTitles() const {
    
    std::vector<std::string> titles_vecotr;
    for(AudioTrack* tracks: playlist.getTracks()){
        std::string track_name = tracks->get_title();
        titles_vecotr.push_back(track_name);
    }
    return titles_vecotr; 
}
