#include "AssetBrowserPanel.h"

#include <imgui.h>
#include <filesystem>
#include <string>
#include <vector>

#include "Libs/ImGuiFileDialog/ImGuiFileDialog.h"

static const std::vector<std::string> s_AudioExtensions = {
    ".mp3", ".wav", ".ogg", ".flac", ".aiff", ".aac", ".m4a"
};

void AssetBrowserPanel::OnUpdate(float ts)
{
    
}

void AssetBrowserPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);

    IGFD::FileDialogConfig config;
    config.path = ".";
    config.countSelectionMax = 1;
    config.flags = ImGuiFileDialogFlags_Modal;
    
    if (ImGui::Button("Choose Directory")) {
        ImGuiFileDialog::Instance()->OpenDialog("ChooseDir", "Choose a directory", nullptr, config );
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

    if (std::filesystem::exists(m_RootPath) && std::filesystem::is_directory(m_RootPath))
    {
        ImGui::PushID(m_RootPath.string().c_str());
        
        if (DisplayDirectoryNode(m_RootPath, true))
        {
            DisplayDirectoryRecursive(m_RootPath);
            ImGui::TreePop();
        }
        
        ImGui::PopID();
    }

    ImGui::End();
}

bool AssetBrowserPanel::IsAudioFile(const std::filesystem::path& path)
{
    if (!std::filesystem::is_regular_file(path)) return false;
    auto ext = path.extension().string();
    for (auto& allowed : s_AudioExtensions)
    {
        if (_stricmp(ext.c_str(), allowed.c_str()) == 0)
            return true;
    }
    return false;
}

bool AssetBrowserPanel::DisplayDirectoryNode(const std::filesystem::path& path, bool isRoot)
{
    bool hasAnyChildSelected = false;
    bool hasAllChildrenSelected = true;
    int totalAudioFiles = 0;

    for (auto& child : std::filesystem::recursive_directory_iterator(path))
    {
        if (IsAudioFile(child.path()))
        {
            totalAudioFiles++;
            if (m_Selection[child.path()])
                hasAnyChildSelected = true;
            else
                hasAllChildrenSelected = false;
        }
    }

    if (totalAudioFiles == 0)
        hasAllChildrenSelected = false;

    bool partiallySelected = (hasAnyChildSelected && !hasAllChildrenSelected);
    bool selected = hasAllChildrenSelected && (totalAudioFiles > 0);

    bool checkboxClicked = selected;
    if (ImGui::Checkbox("##chk", &checkboxClicked))
    {
        m_Selection[path] = checkboxClicked;
        SetDirectorySelectionRecursive(path, checkboxClicked);
    }

    if (partiallySelected)
    {
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        ImVec2 min = ImGui::GetItemRectMin();
        ImVec2 max = ImGui::GetItemRectMax();
        float pad = (max.y - min.y) * 0.25f;
        ImVec2 dashMin(min.x + pad, min.y + (max.y - min.y) * 0.42f);
        ImVec2 dashMax(max.x - pad, min.y + (max.y - min.y) * 0.55f);
        drawList->AddRectFilled(dashMin, dashMax, ImGui::GetColorU32(ImGuiCol_CheckMark));
    }

    ImGui::SameLine();
    ImGuiTreeNodeFlags flags = isRoot ? ImGuiTreeNodeFlags_DefaultOpen : ImGuiTreeNodeFlags_OpenOnArrow;
    return ImGui::TreeNodeEx(path.filename().string().c_str(), flags);
}

void AssetBrowserPanel::DisplayDirectoryRecursive(const std::filesystem::path& directory)
{
    for (auto& entry : std::filesystem::directory_iterator(directory))
    {
        const std::filesystem::path& path = entry.path();
        bool isDir = entry.is_directory();
        bool isAudio = IsAudioFile(path);
        
        if (isDir && !HasAudioFiles(path))
            continue;
            
        if (!isDir && !isAudio)
            continue;

        ImGuiTreeNodeFlags flags = isDir
            ? ImGuiTreeNodeFlags_OpenOnArrow
            : ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;

        ImGui::PushID(path.string().c_str());

        if (isDir)
        {
            if (DisplayDirectoryNode(path, false))
            {
                DisplayDirectoryRecursive(path);
                ImGui::TreePop();
            }
        }
        else if (isAudio)
        {
            bool selected = m_Selection[path];
            if (ImGui::Checkbox("##chk", &selected))
            {
                m_Selection[path] = selected;
            }

            ImGui::SameLine();
            ImGui::TreeNodeEx(path.filename().string().c_str(), flags);
            m_Selection[path] = selected;
        }

        ImGui::PopID();
    }
}


void AssetBrowserPanel::SetDirectorySelectionRecursive(const std::filesystem::path& directory, bool selected)
{
    for (auto& entry : std::filesystem::directory_iterator(directory))
    {
        const std::filesystem::path& path = entry.path();
        bool isDir = entry.is_directory();

        if (isDir)
        {
            m_Selection[path] = selected;
            SetDirectorySelectionRecursive(path, selected);
        }
        else if (IsAudioFile(path))
        {
            m_Selection[path] = selected;
        }
    }
}

bool AssetBrowserPanel::HasAudioFiles(const std::filesystem::path& directory)
{
    for (auto& entry : std::filesystem::recursive_directory_iterator(directory))
    {
        if (IsAudioFile(entry.path()))
            return true;
    }
    return false;
}
