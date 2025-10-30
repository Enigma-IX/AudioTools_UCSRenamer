#include "AssetBrowserPanel.h"

#include <imgui.h>

#include "Libs/ImGuiFileDialog/ImGuiFileDialog.h"

static const std::vector<std::string> s_AudioExtensions = {
    ".mp3", ".wav", ".ogg", ".flac", ".aiff", ".aac", ".m4a"
};


void AssetBrowserPanel::OnUpdate(float ts)
{
    if (m_RootPath != m_PreviousRootPath)
    {
        m_RootNode.reset();
        if (std::filesystem::exists(m_RootPath) && std::filesystem::is_directory(m_RootPath))
            m_RootNode = BuildTree(m_RootPath);

        m_PreviousRootPath = m_RootPath;
    }
}

void AssetBrowserPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);

    IGFD::FileDialogConfig config;
    config.path = ".";
    config.countSelectionMax = 1;
    config.flags = ImGuiFileDialogFlags_Modal;

    if (ImGui::Button("Choose Directory")) {
        ImGuiFileDialog::Instance()->OpenDialog("ChooseDir", "Choose a directory", nullptr, config);
    }

    if (ImGuiFileDialog::Instance()->Display("ChooseDir", ImGuiWindowFlags_NoCollapse, ImVec2(700, 400))) {
        if (ImGuiFileDialog::Instance()->IsOk()) {
            m_RootPath = ImGuiFileDialog::Instance()->GetCurrentPath();
        }
        ImGuiFileDialog::Instance()->Close();
    }

    ImGui::Separator();
    ImGui::Text("Path : %s", m_RootPath.string().c_str());
    ImGui::Separator();

    if (m_RootNode)
    {
        if (ImGui::Button("Refresh")) {
            m_RootNode = BuildTree(m_RootPath);
        }

        ImGui::Separator();

        DrawNode(m_RootNode, true);
    }
    else
    {
        ImGui::TextDisabled("No directory selected.");
    }

    ImGui::End();
}

std::vector<std::filesystem::path> AssetBrowserPanel::GetSelectedAudioFiles() const
{
    std::vector<std::filesystem::path> selectedFiles;
    
    std::function<void(const std::shared_ptr<FileNode>&)> traverse;
    traverse = [&](const std::shared_ptr<FileNode>& node)
    {
        if (node->isAudioFile && node->selected)
        {
            selectedFiles.push_back(node->path);
        }

        for (const auto& child : node->children)
        {
            traverse(child);
        }
    };

    if (m_RootNode)
    {
        traverse(m_RootNode);
    }

    return selectedFiles;
}

std::vector<std::filesystem::path>& AssetBrowserPanel::GetSelectedAudioFilesCached() const
{
    if (m_SelectionDirty)
    {
        m_CachedSelection = GetSelectedAudioFiles();
        m_SelectionDirty = false;
    }
    return m_CachedSelection;
}

std::shared_ptr<FileNode> AssetBrowserPanel::BuildTree(const std::filesystem::path& dir)
{
    auto node = std::make_shared<FileNode>();
    node->path = dir;
    node->name = dir.filename().string();
    node->isDirectory = std::filesystem::is_directory(dir);

    if (!node->isDirectory)
    {
        node->isAudioFile = IsAudioFile(dir);
        node->hasAudioInSubtree = node->isAudioFile;
        return node;
    }

    try {
        for (auto& entry : std::filesystem::directory_iterator(dir))
        {
            auto child = BuildTree(entry.path());
            if (child)
                node->children.push_back(child);
        }
    }
    catch (...) {}

    node->hasAudioInSubtree = std::any_of(node->children.begin(), node->children.end(),
        [](const std::shared_ptr<FileNode>& c) { return c->hasAudioInSubtree; });

    return node;
}

bool AssetBrowserPanel::IsAudioFile(const std::filesystem::path& path)
{
    if (!std::filesystem::is_regular_file(path))
        return false;

    auto ext = path.extension().string();
    
    std::transform(ext.begin(), ext.end(), ext.begin(),
        [](unsigned char c) { return std::tolower(c); });
    
    for (const auto& allowed : s_AudioExtensions)
    {
        if (ext == allowed)
            return true;
    }
    return false;
}

void AssetBrowserPanel::DrawNode(const std::shared_ptr<FileNode>& node, bool isRoot)
{
    if (!node->hasAudioInSubtree)
        return;

    ImGuiTreeNodeFlags flags =
        node->isDirectory ? ImGuiTreeNodeFlags_OpenOnArrow :
        ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

    bool fully = IsFullySelected(node);
    bool partial = IsPartiallySelected(node);

    bool checkboxState = fully;
    
    ImGui::PushID(node->path.string().c_str());
    
    ImVec2 cursorPos = ImGui::GetCursorScreenPos();
    if (ImGui::Checkbox("##chk", &checkboxState))
    {
        node->selected = checkboxState;
        SetSelectionRecursive(node, checkboxState);
    }
    
    if (partial && !fully)
    {
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        ImVec2 min = cursorPos;
        ImVec2 max = ImVec2(cursorPos.x + ImGui::GetFrameHeight(), 
                            cursorPos.y + ImGui::GetFrameHeight());
        float pad = (max.y - min.y) * 0.25f;
        ImVec2 dashMin(min.x + pad, min.y + (max.y - min.y) * 0.42f);
        ImVec2 dashMax(max.x - pad, min.y + (max.y - min.y) * 0.55f);
        drawList->AddRectFilled(dashMin, dashMax, ImGui::GetColorU32(ImGuiCol_CheckMark));
    }

    ImGui::SameLine();

    bool open = ImGui::TreeNodeEx(node->name.c_str(), flags);
    if (node->isDirectory && open)
    {
        for (auto& child : node->children)
            DrawNode(child, false);
        ImGui::TreePop();
    }
    ImGui::PopID();
}

void AssetBrowserPanel::SetSelectionRecursive(const std::shared_ptr<FileNode>& node, bool selected)
{
    node->selected = selected;
    for (auto& child : node->children)
        SetSelectionRecursive(child, selected);

    InvalidateSelectionCache();
}

bool AssetBrowserPanel::IsFullySelected(const std::shared_ptr<FileNode>& node)
{
    if (node->isAudioFile)
        return node->selected;
    if (!node->isDirectory)
        return false;

    if (node->children.empty())
        return false;

    bool all = true;
    for (auto& child : node->children)
    {
        if (!child->hasAudioInSubtree)
            continue;
        all &= IsFullySelected(child);
    }

    return all;
}

bool AssetBrowserPanel::IsPartiallySelected(const std::shared_ptr<FileNode>& node)
{
    if (node->isAudioFile)
        return false;
    if (!node->isDirectory)
        return false;

    bool hasSelected = false;
    bool hasUnselected = false;
    
    for (auto& child : node->children)
    {
        if (!child->hasAudioInSubtree)
            continue;
            
        if (IsFullySelected(child))
            hasSelected = true;
        else if (IsPartiallySelected(child))
        {
            hasSelected = true;
            hasUnselected = true;
        }
        else
            hasUnselected = true;
    }
    
    return hasSelected && hasUnselected;
}