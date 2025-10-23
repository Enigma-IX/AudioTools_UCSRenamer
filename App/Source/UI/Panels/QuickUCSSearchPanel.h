#pragma once
#include "ImGuiPanel.h"

class QuickUCSSearchPanel : public ImGuiPanel
{
public:
    QuickUCSSearchPanel(const char* name = "Quick UCS Search") { m_Name = name;}
    ~QuickUCSSearchPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
    
};
