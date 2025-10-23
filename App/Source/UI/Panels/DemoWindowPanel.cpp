#include "DemoWindowPanel.h"

#include <imgui.h>

void DemoWindowPanel::OnUpdate(float ts)
{
    
}

void DemoWindowPanel::OnRender()
{
    ImGui::ShowDemoWindow(&m_Visible);
}
