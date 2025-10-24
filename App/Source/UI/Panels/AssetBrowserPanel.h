#pragma once
#include "ImGuiPanel.h"

#include <filesystem>
#include <unordered_map>

class AssetBrowserPanel : public ImGuiPanel
{
public:
    AssetBrowserPanel(const char* name = "Asset Browser") { m_Name = name;  }
    ~AssetBrowserPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;

private:
    void DisplayDirectoryRecursive(const std::filesystem::path& directory);
    void SetDirectorySelectionRecursive(const std::filesystem::path& directory, bool selected);
    bool HasAudioFiles(const std::filesystem::path& directory);
    bool IsAudioFile(const std::filesystem::path& path);
    bool DisplayDirectoryNode(const std::filesystem::path& path, bool isRoot);

private:
    std::filesystem::path m_RootPath;
    
    std::unordered_map<std::filesystem::path, bool> m_Selection;
};
