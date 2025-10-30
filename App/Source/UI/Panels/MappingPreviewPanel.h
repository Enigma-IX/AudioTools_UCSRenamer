#pragma once
#include "ImGuiPanel.h"

class MappingPreviewPanel : public ImGuiPanel
{
public:
    MappingPreviewPanel(const char* name = "Mapping Preview") { m_Name = name;}
    ~MappingPreviewPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;

};
