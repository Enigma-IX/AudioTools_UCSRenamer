#include "UCSDatabasePanel.h"

#include <imgui.h>

void UCSDatabasePanel::OnUpdate(float ts)
{
    
}

void UCSDatabasePanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible);

    // TODO : UCS Database content goes here
    
    ImGui::End();
}
