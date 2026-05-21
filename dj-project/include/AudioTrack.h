#pragma once

#include <string>
#include "PointerWrapper.h"
#include <memory>
#include <vector>

class AudioTrack {
protected:
    std::string title;
    std::vector<std::string> artists;
    int duration_seconds;
    int bpm;  
    double* waveform_data;  
    size_t waveform_size;   

public:
    

    AudioTrack(const std::string& title, const std::vector<std::string>& artists, 
               int duration, int bpm, size_t waveform_samples = 1000);

    

    

    virtual ~AudioTrack();

    

    AudioTrack(const AudioTrack& other);

    

    AudioTrack& operator=(const AudioTrack& other);

    

    AudioTrack(AudioTrack&& other) noexcept;

    

    AudioTrack& operator=(AudioTrack&& other) noexcept;

    

    

    virtual void load() = 0;

    

    virtual void analyze_beatgrid() = 0;

    

    virtual double get_quality_score() const = 0;

    

    virtual PointerWrapper<AudioTrack> clone() const = 0;

    

    void get_waveform_copy(double* buffer, size_t buffer_size) const;
    
    
    std::string get_title() const { return title; }
    int get_bpm() const { return bpm; }
    int get_duration() const { return duration_seconds; }
    std::vector<std::string> get_artists() const { return artists; }
    void bpm_set(int bpm_toset){
        bpm=bpm_toset;
    }
};