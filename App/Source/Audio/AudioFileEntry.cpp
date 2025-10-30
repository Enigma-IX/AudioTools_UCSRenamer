#include "AudioFileEntry.h"

AudioFileEntry::AudioFileEntry(const std::filesystem::path& path)
    : m_Path(path)
    , m_Filename(path.filename().string())
{
    LoadMetadata();
}

void AudioFileEntry::LoadMetadata()
{
    if (m_MetadataLoaded) return;
    
    // TODO: Utiliser une lib audio (libsndfile, minimp3, etc.)
    // Pour l'instant, placeholder
    m_Metadata.length = 0.0f;
    m_Metadata.sampleRate = 0;
    m_Metadata.channels = 0;
    m_Metadata.bitDepth = 0;
    
    m_MetadataLoaded = true;
}

const std::vector<float>& AudioFileEntry::GetWaveformData()
{
    if (!m_WaveformLoaded)
    {
        LoadWaveform();
    }
    return m_WaveformData;
}

void AudioFileEntry::LoadWaveform()
{
    if (m_WaveformLoaded) return;
    
    // TODO: Charger et downsampler la waveform pour affichage
    // Par exemple, 1000-2000 samples pour une visualisation fluide
    
    m_WaveformLoaded = true;
}

std::string AudioFileEntry::GetPreviewName() const
{
    if (!m_UCSNaming.IsValid())
        return m_Filename;

    auto artist = m_Metadata.originator.empty() ? "" : m_Metadata.originator + "_";
    auto library = m_Metadata.library.empty() ? "" : m_Metadata.library;

    // Format UCS: CatID_NewName_(artist)_(library).ext
    std::string preview = m_UCSNaming.catID + "_" +
                         m_UCSNaming.newName +
                         artist +
                         library +
                         m_Path.extension().string();
    
    return preview;
}

bool AudioFileEntry::ApplyRename()
{
    if (!m_UCSNaming.IsValid())
        return false;
    
    std::filesystem::path newPath = m_Path.parent_path() / GetPreviewName();
    
    try
    {
        std::filesystem::rename(m_Path, newPath);
        m_Path = newPath;
        m_Filename = newPath.filename().string();
        return true;
    }
    catch (const std::exception& e)
    {
        // Log error
        return false;
    }
}