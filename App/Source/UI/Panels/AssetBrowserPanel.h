#pragma once
#include "ImGuiPanel.h"

#include <filesystem>
#include <unordered_map>

struct FileNode {
    std::string name;
    std::filesystem::path path;
    bool isDirectory = false;
    bool isAudioFile = false;
    bool hasAudioInSubtree = false;
    bool selected = false;
    std::vector<std::shared_ptr<FileNode>> children;
};

class AssetBrowserPanel : public ImGuiPanel
{
public:
    AssetBrowserPanel(const char* name = "Asset Browser") { m_Name = name;  }
    ~AssetBrowserPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;

    std::vector<std::filesystem::path> GetSelectedAudioFiles() const;
    std::vector<std::filesystem::path>& GetSelectedAudioFilesCached() const;

private:
    std::shared_ptr<FileNode> BuildTree(const std::filesystem::path& dir);
    void DrawNode(const std::shared_ptr<FileNode>& node, bool isRoot);
    bool IsAudioFile(const std::filesystem::path& path);
    void SetSelectionRecursive(const std::shared_ptr<FileNode>& node, bool selected);
    bool IsFullySelected(const std::shared_ptr<FileNode>& node);
    bool IsPartiallySelected(const std::shared_ptr<FileNode>& node);

private:
    std::filesystem::path m_RootPath = std::filesystem::current_path();
    std::filesystem::path m_PreviousRootPath;
    std::shared_ptr<FileNode> m_RootNode;
    
    std::unordered_map<std::filesystem::path, bool> m_Selection;

    mutable std::vector<std::filesystem::path> m_CachedSelection;
    mutable bool m_SelectionDirty = true;
    
    void InvalidateSelectionCache() { m_SelectionDirty = true; }

};
