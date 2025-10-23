#pragma once
#include "ImGuiPanel.h"

class DemoWindowPanel : public ImGuiPanel
{
public:
    DemoWindowPanel() {}
    virtual ~DemoWindowPanel() override {}
    
    virtual void OnRender() override;
    virtual void OnUpdate(float ts) override;
};
