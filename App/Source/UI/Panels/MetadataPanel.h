#pragma once
#include "ImGuiPanel.h"

class MetadataPanel : public ImGuiPanel
{
public:
    MetadataPanel(const char* name = "Metadata") { m_Name = name;}
    ~MetadataPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
    
};
