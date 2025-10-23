#pragma once

class ImGuiPanel
{
public:
    virtual ~ImGuiPanel() = default;

    virtual void OnUpdate(float ts) {}
    virtual void OnRender() {}

    void SetVisible(bool visible) { m_Visible = visible; }
    bool IsVisible() const { return m_Visible; }

    void SetEnabled(bool enabled) { m_Enabled = enabled; }
    bool IsEnabled() const { return m_Enabled; }

protected:
    bool m_Visible = true;
    bool m_Enabled = true;
};