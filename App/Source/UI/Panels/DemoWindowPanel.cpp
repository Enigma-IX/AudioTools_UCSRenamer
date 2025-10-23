#include "DemoWindowPanel.h"

#include <imgui.h>

void DemoWindowPanel::OnUpdate(float ts)
{
    ImGuiPanel::OnUpdate(ts);
}

void DemoWindowPanel::OnRender()
{
    ImGui::ShowDemoWindow(&m_Visible);
}
