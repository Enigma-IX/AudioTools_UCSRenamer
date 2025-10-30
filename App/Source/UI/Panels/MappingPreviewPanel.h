#pragma once
#include "ImGuiPanel.h"
#include "Audio/AudioFileEntry.h"

class MappingPreviewPanel : public ImGuiPanel
{
public:
    MappingPreviewPanel(const char* name = "Mapping Preview") { m_Name = name;}
    ~MappingPreviewPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;

    void RefreshFileList(const std::vector<std::filesystem::path>& paths);
    
    std::shared_ptr<AudioFileEntry> GetCurrentlySelectedEntry() const;
    const std::vector<std::shared_ptr<AudioFileEntry>>& GetAllEntries() const { return m_AudioEntries; }
    
    // Bulk operations
    void ApplyAllRenames(); // TO DO : Dans RenameSettingsPanel
    void AutoGenerateUCSNames(); // TO DO : Via ta future database

private:
    std::vector<std::shared_ptr<AudioFileEntry>> m_AudioEntries;
    int m_CurrentlySelectedIndex = -1;

};
