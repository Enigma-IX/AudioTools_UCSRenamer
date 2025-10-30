#pragma once
#include <imgui.h>
#include <optional>

#include "Core/Layer.h"

class ImGuiPanel
{
public:
    ImGuiPanel() = default;
    virtual ~ImGuiPanel() = default;

    virtual void OnUpdate(float ts) = 0;
    virtual void OnRender() = 0;

    virtual void OnShow() {}
    virtual void OnHide() {}

    virtual void OnEnable() {}
    virtual void OnDisable() {}

    void SetVisible(bool visible) { if (m_Visible != visible) { m_Visible = visible; m_Visible ? OnShow() : OnHide(); }}
    bool IsVisible() const { return m_Visible; }

    void SetEnabled(bool enabled) { if (m_Enabled != enabled) { m_Enabled = enabled; m_Enabled ? OnEnable() : OnDisable(); }}
    bool IsEnabled() const { return m_Enabled; }

    virtual void SetName(const char* name) { m_Name = name; }
    virtual const char* GetName() const { return m_Name; }

    void SetToggleShortcut(ImGuiKey key) { m_ToggleShortcut = key; }
    std::optional<ImGuiKey> GetToggleShortcut() const { return m_ToggleShortcut; }

    Core::Layer* GetOwnerLayer() const { return m_Owner; }
    void SetOwnerLayer(Core::Layer* layer) { m_Owner = layer; }

protected:
    Core::Layer* m_Owner = nullptr;
    
    bool m_Visible = true;
    bool m_Enabled = true;

    ImGuiWindowFlags m_WindowFlags = ImGuiWindowFlags_NoCollapse;

    std::optional<ImGuiKey> m_ToggleShortcut;

    const char* m_Name = "Panel";
};
