#include "AudioPreviewPanel.h"

#include <imgui.h>

void AudioPreviewPanel::OnUpdate(float ts)
{
    
}

void AudioPreviewPanel::OnRender()
{
    ImGui::Begin(m_Name, &m_Visible);

    // TODO : Implement audio preview functionality here
    
    ImGui::End();
}
