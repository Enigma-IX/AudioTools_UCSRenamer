#pragma once
#include "ImGuiPanel.h"

class AssetBrowserPanel : public ImGuiPanel
{
public:
    AssetBrowserPanel(const char* name = "Asset Browser") { m_Name = name;}
    ~AssetBrowserPanel() override = default;
    
    void OnUpdate(float ts) override;
    void OnRender() override;
private:
    
};
