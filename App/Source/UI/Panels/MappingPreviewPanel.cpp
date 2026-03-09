#include "MappingPreviewPanel.h"

#include <imgui.h>
#include <filesystem>
#include <LlmOutputParser.h>

#include "AssetBrowserPanel.h"
#include "ImGuiLayer.h"

static std::string GetClassifierDataDir() {
    std::filesystem::path base = std::filesystem::current_path();
    std::vector<std::filesystem::path> candidates = {
        base / "Classifier" / "Data",
        base / ".." / "Classifier" / "Data",
        base / ".." / ".." / "Classifier" / "Data",
        base / ".." / ".." / ".." / "Classifier" / "Data",
    };
    for (const auto& p : candidates) {
        std::filesystem::path can = std::filesystem::absolute(p).lexically_normal();
        if (std::filesystem::exists(can)) return can.string();
    }
    return (base / ".." / "Classifier" / "Data").lexically_normal().string();
}

void MappingPreviewPanel::RefreshFileList(const std::vector<std::filesystem::path>& paths)
{
    m_AudioEntries.clear();
    m_CurrentlySelectedIndex = -1;
    
    for (const auto& path : paths)
    {
        m_AudioEntries.push_back(std::make_shared<AudioFileEntry>(path));
    }
}

void MappingPreviewPanel::OnUpdate(float ts)
{
    
}

void MappingPreviewPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);

    auto ownerLayer = static_cast<ImGuiLayer*>(m_Owner);
    auto selectedPaths = ownerLayer->GetPanel<AssetBrowserPanel>()->GetSelectedAudioFiles();
    
    // Rafraîchir si la sélection a changé
    static size_t lastPathCount = 0;
    if (selectedPaths.size() != lastPathCount)
    {
        RefreshFileList(selectedPaths);
        lastPathCount = selectedPaths.size();
    }

    if (m_AudioEntries.empty())
    {
        ImGui::TextDisabled("No audio files selected.");
        ImGui::End();
        return;
    }
    
    // Classifier version selector: V1, V2, or V3
    const char* modeNames[] = { "V1 (Embedding)", "V2 (SLM)", "V3 (Hybrid)" };
    int modeInt = static_cast<int>(m_ClassifierMode);
    if (ImGui::Combo("Classifier version", &modeInt, modeNames, 3))
    {
        m_ClassifierMode = static_cast<ClassifierMode>(modeInt);
    }
    ImGui::SameLine();
    if (ImGui::Button("Auto-Generate UCS Names"))
    {
        AutoGenerateUCSNames();
    }
    ImGui::SameLine();
    if (ImGui::Button("Apply All Renames"))
    {
        ImGui::OpenPopup("ConfirmRename");
    }
    
    // Popup de confirmation
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    
    if (ImGui::BeginPopupModal("ConfirmRename", NULL, ImGuiWindowFlags_AlwaysAutoResize))
    {
        // Compter combien de fichiers vont être renommés
        int validRenameCount = 0;
        for (const auto& entry : m_AudioEntries)
        {
            if (entry->GetUCSNaming().IsValid())
                validRenameCount++;
        }
        
        ImGui::Text("Are you sure you want to rename %d file(s)?", validRenameCount);
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "This action cannot be undone!");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();
        
        // Boutons de confirmation
        if (ImGui::Button("Yes, Rename", ImVec2(120, 0)))
        {
            ApplyAllRenames();
            ImGui::CloseCurrentPopup();
        }
        
        ImGui::SameLine();
        
        if (ImGui::Button("Cancel", ImVec2(120, 0)))
        {
            ImGui::CloseCurrentPopup();
        }
        
        ImGui::SetItemDefaultFocus();
        
        ImGui::EndPopup();
    }
    
    ImGui::Separator();

    if (ImGui::BeginTable("##MappingTable", 6, 
        ImGuiTableFlags_Borders | 
        ImGuiTableFlags_RowBg | 
        ImGuiTableFlags_ScrollY |
        ImGuiTableFlags_Resizable))
    {
        ImGui::TableSetupColumn("Filename", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("New Name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Sub-Category", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Description", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Length", ImGuiTableColumnFlags_WidthFixed, 80.0f);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        
        for (int i = 0; i < m_AudioEntries.size(); i++)
        {
            auto& entry = m_AudioEntries[i];
            
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            
            ImGuiSelectableFlags flags = ImGuiSelectableFlags_SpanAllColumns | 
                                        ImGuiSelectableFlags_AllowOverlap;
            
            bool isSelected = (m_CurrentlySelectedIndex == i);
            
            if (ImGui::Selectable(("##row" + std::to_string(i)).c_str(), 
                                 isSelected, flags, ImVec2(0, 0)))
            {
                m_CurrentlySelectedIndex = i;
            }
            
            ImGui::SameLine();
            ImGui::Text("%s", entry->GetFilename().c_str());
            
            ImGui::TableNextColumn();
            // Afficher le preview du nouveau nom
            if (entry->GetUCSNaming().IsValid())
                ImGui::TextColored(ImVec4(0.4f, 1.0f, 0.4f, 1.0f), "%s", entry->GetPreviewName().c_str());
            else
                ImGui::TextDisabled("Not set");
            
            ImGui::TableNextColumn();
            ImGui::Text("%s", entry->GetUCSNaming().category.c_str());
            
            ImGui::TableNextColumn();
            ImGui::Text("%s", entry->GetUCSNaming().subCategory.c_str());
            
            ImGui::TableNextColumn();
            ImGui::Text("%s", entry->GetUCSNaming().description.c_str());
            
            ImGui::TableNextColumn();
            float duration = entry->GetMetadata().length;
            int minutes = (int)duration / 60;
            int seconds = (int)duration % 60;
            ImGui::Text("%02d:%02d", minutes, seconds);
        }
        
        ImGui::EndTable();
    }
    
    ImGui::End();
}

std::shared_ptr<AudioFileEntry> MappingPreviewPanel::GetCurrentlySelectedEntry() const
{
    if (m_CurrentlySelectedIndex >= 0 && m_CurrentlySelectedIndex < m_AudioEntries.size())
        return m_AudioEntries[m_CurrentlySelectedIndex];
    return nullptr;
}

void MappingPreviewPanel::ApplyAllRenames()
{
    for (auto& entry : m_AudioEntries)
    {
        if (entry->GetUCSNaming().IsValid())
        {
            entry->ApplyRename();
        }
    }
}

void MappingPreviewPanel::AutoGenerateUCSNames()
{
    if (!m_Classifier)
    {
        std::string dataDir = GetClassifierDataDir();
        ClassifierConfig config;
        config.catalogPath = dataDir + "/UCS v8.2.1 - UCS v8.2.1.csv";
        config.embeddingIndexPath = dataDir + "/ucs_embeddings.bin";
        config.embeddingModelPath = dataDir + "/all-MiniLM-L6-v2-Q8_0.gguf";
        config.slmModelPath = dataDir + "/SmolLM2-135M-Instruct-Q4_K_S.gguf";
        m_Classifier = std::make_unique<UcsClassifier>(config);
    }

    for (auto& entry : m_AudioEntries)
    {
        LlmResult result = m_Classifier->Classify(entry->GetFilename(), m_ClassifierMode);
        entry->SetUCSCatID(result.cat_id);
        entry->SetUCSName(result.formatted_name);

        std::string category, subCategory, explanation;
        if (m_Classifier->GetCategoryInfo(result.cat_id, category, subCategory, explanation))
        {
            entry->SetUCSCategory(category);
            entry->SetUCSSubCategory(subCategory);
            entry->SetUCSDescription(explanation);
        }
    }
}