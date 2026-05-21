#pragma once

#include <string>
#include <unordered_map>

class ConfigurationManager {
private:
    int cache_size;
    int bpm_tolerance;
    bool auto_sync;
    
    
    std::unordered_map<std::string, std::string> additional_settings;

public:
    

    ConfigurationManager();
    
    

    bool loadFromFile(const std::string& config_path);
    
    
    int getCacheSize() const { return cache_size; }
    int getBPMTolerance() const { return bpm_tolerance; }
    bool getAutoSync() const { return auto_sync; }
    
    

    std::string getSetting(const std::string& key) const;
    
    

    void displayConfiguration() const;
};