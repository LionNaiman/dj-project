#ifndef MP3TRACK_H
#define MP3TRACK_H

#include "AudioTrack.h"

class MP3Track : public AudioTrack {
private:
    int bitrate;        
    bool has_id3_tags;  

public:
    

    MP3Track(const std::string& title, const std::vector<std::string>& artists, 
             int duration, int bpm, int bitrate, bool has_tags = true);

    

    

    void load() override;

    

    void analyze_beatgrid() override;

    

    double get_quality_score() const override;

    

    PointerWrapper<AudioTrack> clone() const override;

    
    int get_bitrate() const { return bitrate; }
    bool has_tags() const { return has_id3_tags; }
};

#endif 