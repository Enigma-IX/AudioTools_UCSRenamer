#pragma once
#include "ImGuiPanel.h"

class LogsPanel : public ImGuiPanel
{
public:
    LogsPanel(const char* name = "Logs") { m_Name = name;}
    ~LogsPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
};
