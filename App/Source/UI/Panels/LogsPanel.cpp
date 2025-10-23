#include "LogsPanel.h"

#include <imgui.h>

void LogsPanel::OnUpdate(float ts)
{
    
}

void LogsPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible);

    // TODO : Implement log display functionality here
    
    ImGui::End();
}
