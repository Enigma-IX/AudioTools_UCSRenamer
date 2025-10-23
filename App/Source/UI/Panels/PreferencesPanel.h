#pragma once
#include "ImGuiPanel.h"

class PreferencesPanel : public ImGuiPanel
{
public:
    PreferencesPanel(const char* name = "Preferences") { m_Name = name;}
    ~PreferencesPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
    
};
