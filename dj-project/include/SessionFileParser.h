#pragma once

#include <string>
#include <vector>
#include <map>
#include <fstream>

struct SessionConfig {
    std::string app_name;
    std::string version;

    
    
    struct TrackInfo {
        std::string type;        
        std::string title;
        std::vector<std::string> artists;  
        int duration_seconds;
        int bpm;
        int extra_param1;        
        int extra_param2;        
        
        TrackInfo() 
            : type(""), 
              title(""), 
              artists(), 
              duration_seconds(0), 
              bpm(0), 
              extra_param1(0), 
              extra_param2(0) {}
    };
    
    std::vector<TrackInfo> library_tracks;
    
    
    int controller_cache_size;
    
    
    int default_crossfade_time;
    int bpm_tolerance;
    bool auto_sync;
    
    
    std::map<std::string, std::vector<int>> playlists;
    SessionConfig() 
        : app_name(""), 
          version(""), 
          library_tracks(), 
          controller_cache_size(8), 
          default_crossfade_time(5), 
          bpm_tolerance(10), 
          auto_sync(true), 
          playlists() {}
};

struct PlaylistData {
    std::string name;
    std::string comment;  
    
    struct PlaylistTrack {
        std::string type;        
        std::string title;
        std::string artist;
        int duration_seconds;
        int bpm;
        int extra_param1;        
        int extra_param2;        
    };
    
    std::vector<PlaylistTrack> tracks;
};

class SessionFileParser {
public:
    

    static bool parse_config_file(const std::string& config_path, SessionConfig& config);
    
    

    static bool parse_playlist_file(const std::string& playlist_path, PlaylistData& playlist_data);
    
    

    static std::string extract_playlist_name(const std::string& playlist_path);
    
    

    static bool validate_track_format(const std::string& line);

private:
    

    static std::vector<std::string> split_string(const std::string& str, char delimiter);
    
    

    static std::string trim_string(const std::string& str);
    
    

    static bool parse_bool(const std::string& str);
    
    

    static bool is_comment_line(const std::string& line);
    
    

    static bool parse_key_value(const std::string& line, std::string& key, std::string& value);
    
    

    static bool parse_library_track(const std::string& line, SessionConfig::TrackInfo& track_info);
    
    

    static std::vector<std::string> parse_artist_list(const std::string& artist_str);
    
    

    static bool parse_playlist_line(const std::string& line, std::string& playlist_name, std::vector<int>& track_indices);
    
    

    static bool parse_playlist_track(const std::string& line, PlaylistData::PlaylistTrack& track);
};