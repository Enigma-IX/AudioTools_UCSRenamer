#include "AssetBrowserPanel.h"

#include <imgui.h>

void AssetBrowserPanel::OnUpdate(float ts)
{
    
}

void AssetBrowserPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible, m_WindowFlags);

    // TODO : Implement Asset Browser UI    
    
    ImGui::End();
}
