#pragma once

class ImGuiPanel
{
public:
    ImGuiPanel() = default;
    virtual ~ImGuiPanel() = default;

    virtual void OnUpdate(float ts) = 0;
    virtual void OnRender() = 0;

    void SetVisible(bool visible) { m_Visible = visible; }
    bool IsVisible() const { return m_Visible; }

    void SetEnabled(bool enabled) { m_Enabled = enabled; }
    bool IsEnabled() const { return m_Enabled; }

    // name string for menu display
    virtual const char* GetName() const { return m_Name; }
    virtual void SetName(const char* name) { m_Name = name; }

protected:
    bool m_Visible = true;
    bool m_Enabled = true;

    const char* m_Name = "Panel";
};