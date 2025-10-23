#pragma once
#include "ImGuiPanel.h"

class AudioPreviewPanel : public ImGuiPanel
{
public:
    AudioPreviewPanel(const char* name = "Audio Preview") { m_Name = name;}
    ~AudioPreviewPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
    
};
