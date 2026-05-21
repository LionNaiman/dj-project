#include "AudioTrack.h"
#include <iostream>
#include <cstring>
#include <random>

AudioTrack::AudioTrack(const std::string& title, const std::vector<std::string>& artists, 
                      int duration, int bpm, size_t waveform_samples)
    : title(title), artists(artists), duration_seconds(duration), bpm(bpm), 
      waveform_data(nullptr), waveform_size(waveform_samples) {

    
    waveform_data = new double[waveform_size];

    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(-1.0, 1.0);

    for (size_t i = 0; i < waveform_size; ++i) {
        waveform_data[i] = dis(gen);
    }
    #ifdef DEBUG
    std::cout << "AudioTrack created: " << title << " by " << std::endl;
    for (const auto& artist : artists) {
        std::cout << artist << " ";
    }
    std::cout << std::endl;
    #endif
}

AudioTrack::~AudioTrack() {
    
    #ifdef DEBUG
    std::cout << "AudioTrack destructor called for: " << title << std::endl;
    #endif
    delete [] waveform_data;
}

AudioTrack::AudioTrack(const AudioTrack& other)
    :title(other.title),
     artists(other.artists),
     duration_seconds(other.duration_seconds),
     bpm(other.bpm),
     waveform_size(other.waveform_size)
{
    
    #ifdef DEBUG
    std::cout << "AudioTrack copy constructor called for: " << other.title << std::endl;
    #endif
    waveform_data= new double [waveform_size];
    for(size_t i=0; i< waveform_size; i=i+1){
        waveform_data[i]=other.waveform_data[i];
    }

}

AudioTrack& AudioTrack::operator=(const AudioTrack& other) {
    
    #ifdef DEBUG
    std::cout << "AudioTrack copy assignment called for: " << other.title << std::endl;
    #endif
    
    if(this==&other){
    return *this;
    }
    title=other.title;
    artists=other.artists;
    duration_seconds=other.duration_seconds;
    waveform_size=other.waveform_size;
    bpm=other.bpm;

    delete [] waveform_data;
    waveform_data = new double [waveform_size];
    for (int i=0; i<waveform_size; i=i+1){
        waveform_data[i]= other.waveform_data[i];
    }
    return *this;
}

AudioTrack::AudioTrack(AudioTrack&& other) noexcept
    :title(std::move(other.title)),
     artists(std::move(other.artists)),
     duration_seconds(other.duration_seconds),
     bpm(other.bpm),
      waveform_size(other.waveform_size)
{
    
    #ifdef DEBUG
    std::cout << "AudioTrack move constructor called for: " << other.title << std::endl;
    #endif
    waveform_data= other.waveform_data;
    other.waveform_data=nullptr;
    other.waveform_size=0;
    
}

AudioTrack& AudioTrack::operator=(AudioTrack&& other) noexcept {
    

    #ifdef DEBUG
    std::cout << "AudioTrack move assignment called for: " << other.title << std::endl;
    #endif
    
    if (this == &other){ 
        return *this;
    }
    title=std::move(other.title);
    artists=std::move(other.artists);
    bpm=other.bpm;
    duration_seconds=other.duration_seconds;
    waveform_size=other.waveform_size;
    delete [] this->waveform_data;
    waveform_data=other.waveform_data;
    other.waveform_data=nullptr;
    other.waveform_size=0;

    return *this;
}

void AudioTrack::get_waveform_copy(double* buffer, size_t buffer_size) const {
    if (buffer && waveform_data && buffer_size <= waveform_size) {
        std::memcpy(buffer, waveform_data, buffer_size * sizeof(double));
    }
}