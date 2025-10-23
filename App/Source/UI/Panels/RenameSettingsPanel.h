#pragma once
#include "ImGuiPanel.h"

class RenameSettingsPanel : public ImGuiPanel
{
public:
    RenameSettingsPanel(const char* name = "Rename Settings") { m_Name = name;}
    ~RenameSettingsPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
    
};
