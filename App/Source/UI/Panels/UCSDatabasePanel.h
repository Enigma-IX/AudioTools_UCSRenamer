#pragma once
#include "ImGuiPanel.h"

class UCSDatabasePanel : public ImGuiPanel
{
public:
    UCSDatabasePanel(const char* name = "UCS Database") { m_Name = name;}
    ~UCSDatabasePanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
    
};
