#include "MappingPreviewPanel.h"

#include <imgui.h>

void MappingPreviewPanel::OnUpdate(float ts)
{
    
}

void MappingPreviewPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);

    // TODO : Implement Mapping Preview functionality here
    
    ImGui::End();
}