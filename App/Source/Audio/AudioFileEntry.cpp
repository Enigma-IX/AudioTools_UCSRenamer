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

    // Format UCS: CatID_NewName or CatID_NewName_Artist_Library
    std::string preview = m_UCSNaming.catID + "_" + m_UCSNaming.newName;
    if (!m_Metadata.originator.empty())
        preview += "_" + m_Metadata.originator;
    if (!m_Metadata.library.empty())
        preview += "_" + m_Metadata.library;

    std::string ext = m_Path.has_extension() ? m_Path.extension().string() : ".wav";
    if (!ext.empty() && ext[0] != '.')
        ext = "." + ext;
    preview += ext;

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