#pragma once
#include "ImGuiPanel.h"

class DemoWindowPanel : public ImGuiPanel
{
public:
    DemoWindowPanel(const char* name = "Demo Window") { m_Name = name;}
    virtual ~DemoWindowPanel() override = default;
    
    virtual void OnRender() override;
    virtual void OnUpdate(float ts) override;
};
