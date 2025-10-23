#include "PreferencesPanel.h"

#include <imgui.h>

void PreferencesPanel::OnUpdate(float ts)
{
    
}

void PreferencesPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible);

    // TODO : Preferences content goes here
    
    ImGui::End();
}
