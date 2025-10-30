#include "MappingPreviewPanel.h"

#include <imgui.h>

#include "AssetBrowserPanel.h"
#include "ImGuiLayer.h"

void MappingPreviewPanel::OnUpdate(float ts)
{
    
}

void MappingPreviewPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);
    // TODO : Implement Mapping Preview functionality here

    auto ownerLayer = static_cast<ImGuiLayer*>(m_Owner);

    

    if (ImGui::BeginTable(m_Name, 6, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg))
    {
        ImGui::TableSetupColumn("Filename", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("New Name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Category", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Sub-Category", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Description", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Length", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        
        for (auto& files : ownerLayer->GetPanel<AssetBrowserPanel>()->GetSelectedAudioFiles())
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text(files.filename().string().c_str());
            ImGui::TableNextColumn();
            ImGui::Text("New UCS Name Here");
            ImGui::TableNextColumn();
            ImGui::Text("UCS Category Here");
            ImGui::TableNextColumn();
            ImGui::Text("UCS Sub-Category Here");
            ImGui::TableNextColumn();
            ImGui::Text("UCS Description Here");
            ImGui::TableNextColumn();
            ImGui::Text("File Length Here");
        }
        
        ImGui::EndTable();
    }

    

    
    
    ImGui::End();
}