#pragma once

#include <filesystem>
#include <string>
#include <vector>

struct AudioMetadata
{
    std::string artist;
    int bitDepth = 0;
    int bpm = 0;
    std::string category;
    std::string subCategory;
    std::string cdTitle;
    int channels = 0;
    std::string comments;
    int cueNumber = 0;
    std::string description;
    std::string directory;
    std::filesystem::path folder;
    std::string filename;
    std::string genre;
    float length;
    std::string library;
    std::string originator;
    int sampleRate = 0;
    std::string shortID;
    std::string trackTitle;
    std::string type;
};

struct UCSNaming
{
    std::string newName;
    std::string category;
    std::string subCategory;
    std::string catID;    
    std::string description;
    
    bool IsValid() const { return !catID.empty() && !newName.empty(); }
};

class AudioFileEntry
{
public:
    AudioFileEntry(const std::filesystem::path& path);
    
    const std::filesystem::path& GetPath() const { return m_Path; }
    const std::string& GetFilename() const { return m_Filename; }
    const AudioMetadata& GetMetadata() const { return m_Metadata; }
    const UCSNaming& GetUCSNaming() const { return m_UCSNaming; }
    
    void SetUCSCatID(const std::string& id) { m_UCSNaming.catID = id; }
    void SetUCSName(const std::string& name) { m_UCSNaming.newName = name; }
    void SetUCSCategory(const std::string& cat) { m_UCSNaming.category = cat; }
    void SetUCSSubCategory(const std::string& subCat) { m_UCSNaming.subCategory = subCat; }
    void SetUCSDescription(const std::string& desc) { m_UCSNaming.description = desc; }
    
    const std::vector<float>& GetWaveformData();
    bool HasWaveformLoaded() const { return m_WaveformLoaded; }
    
    std::string GetPreviewName() const;
    
    bool ApplyRename();
    
private:
    std::filesystem::path m_Path;
    std::string m_Filename;
    
    AudioMetadata m_Metadata;
    UCSNaming m_UCSNaming;
    
    std::vector<float> m_WaveformData;
    bool m_WaveformLoaded = false;
    bool m_MetadataLoaded = false;
    
    void LoadMetadata();
    void LoadWaveform();
};