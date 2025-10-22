#pragma once

#include <memory>
#include <functional>
#include <imgui.h>
#include <string>

struct GLFWwindow;

class TitleBar
{
public:
    TitleBar(GLFWwindow* window, const std::string& title);
    ~TitleBar();

    void Render(float& outTitlebarHeight, bool& titleBarHovered);
    
    void SetMenubarCallback(const std::function<void()>& callback) { m_MenubarCallback = callback; }

private:
    void RenderMenubar();
    bool IsMaximized() const;
    
    GLFWwindow* m_Window = nullptr;
    std::string m_Title;
    std::function<void()> m_MenubarCallback;
    
    // Simple colored rectangles as icons
    ImTextureID m_IconMinimize = nullptr;
    ImTextureID m_IconMaximize = nullptr;
    ImTextureID m_IconRestore = nullptr;
    ImTextureID m_IconClose = nullptr;
};