#include "MetadataPanel.h"

#include <imgui.h>

void MetadataPanel::OnUpdate(float ts)
{
    
}

void MetadataPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);

    // TODO : Implement metadata display and editing functionality here.
    
    ImGui::End();
}