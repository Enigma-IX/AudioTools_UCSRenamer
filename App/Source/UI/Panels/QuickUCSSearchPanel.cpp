#include "QuickUCSSearchPanel.h"

#include <imgui.h>

void QuickUCSSearchPanel::OnUpdate(float ts)
{
    
}

void QuickUCSSearchPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);

    // TODO : Implement the Quick UCS Search functionality here.
    
    ImGui::End();
}
