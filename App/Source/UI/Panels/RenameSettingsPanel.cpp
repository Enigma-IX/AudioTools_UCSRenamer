#include "RenameSettingsPanel.h"

#include <imgui.h>

void RenameSettingsPanel::OnUpdate(float ts)
{
    
}

void RenameSettingsPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);
    

    // TODO : Add rename settings UI elements here
    
    ImGui::End();
}
