#include "TitleBar.h"
#include "Core/UI/UI.h"
#include <imgui.h>
#include <imgui_internal.h>
#include <GLFW/glfw3.h>

TitleBar::TitleBar(GLFWwindow* window, const std::string& title)
    : m_Window(window), m_Title(title)
{
}

TitleBar::~TitleBar()
{
}

bool TitleBar::IsMaximized() const
{
    return glfwGetWindowAttrib(m_Window, GLFW_MAXIMIZED) != 0;
}

void TitleBar::Render(float& outTitlebarHeight, bool& titleBarHovered)
{
    const float titlebarHeight = 48.0f;
    const bool isMaximized = IsMaximized();
    float titlebarVerticalOffset = isMaximized ? -6.0f : 0.0f;
    const ImVec2 windowPadding = ImGui::GetCurrentWindow()->WindowPadding;

    ImGui::SetCursorPos(ImVec2(windowPadding.x, windowPadding.y + titlebarVerticalOffset));
    const ImVec2 titlebarMin = ImGui::GetCursorScreenPos();
    const ImVec2 titlebarMax = { ImGui::GetCursorScreenPos().x + ImGui::GetWindowWidth() - windowPadding.y * 2.0f,
                                 ImGui::GetCursorScreenPos().y + titlebarHeight };
    auto* bgDrawList = ImGui::GetBackgroundDrawList();
    auto* fgDrawList = ImGui::GetForegroundDrawList();
    bgDrawList->AddRectFilled(titlebarMin, titlebarMax, ImGui::GetColorU32(UI::Colors::Theme::titlebar));

    // Title bar drag area
    ImGui::SetCursorPos(ImVec2(windowPadding.x, windowPadding.y + titlebarVerticalOffset));
    
    // Calcul dynamique basé sur la position réelle des boutons
    const float buttonWidth = 46.0f;
    const float buttonHeight = 32.0f;
    const float buttonSpacing = 2.0f;
    const int buttonCount = 3; // Minimize, Maximize, Close
    const float rightPadding = 12.0f;

    // Largeur totale de la zone boutons
    const float buttonsTotalWidth = buttonCount * buttonWidth + (buttonCount - 1) * buttonSpacing + rightPadding;

    // Position du début de la zone boutons
    const float dragZoneWidth = ImGui::GetWindowWidth() - buttonsTotalWidth;

    // Zone de drag = tout sauf la zone boutons
    ImGui::SetCursorPos(ImVec2(windowPadding.x, windowPadding.y + titlebarVerticalOffset));
    ImGui::InvisibleButton("##titleBarDragZone", ImVec2(dragZoneWidth, titlebarHeight));
    titleBarHovered = ImGui::IsItemHovered();

    titleBarHovered = ImGui::IsItemHovered();

    if (isMaximized)
    {
        float windowMousePosY = ImGui::GetMousePos().y - ImGui::GetCursorScreenPos().y;
        if (windowMousePosY >= 0.0f && windowMousePosY <= 5.0f)
            titleBarHovered = true;
    }

    // Draw Menubar
    if (m_MenubarCallback)
    {
        ImGui::SetItemAllowOverlap();
        const float logoHorizontalOffset = 16.0f + windowPadding.x;
        ImGui::SetCursorPos(ImVec2(logoHorizontalOffset, 6.0f + titlebarVerticalOffset));
        RenderMenubar();

        if (ImGui::IsItemHovered())
            titleBarHovered = false;
    }

    {
        // Centered Window title
        ImVec2 currentCursorPos = ImGui::GetCursorPos();
        ImVec2 textSize = ImGui::CalcTextSize(m_Title.c_str());
        ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() * 0.5f - textSize.x * 0.5f, 2.0f + windowPadding.y + 12.0f));
        ImGui::Text("%s", m_Title.c_str());
        ImGui::SetCursorPos(currentCursorPos);
    }

    ImDrawList* draw_list = ImGui::GetWindowDrawList();

    // Boutons de contrôle - Style UE5
    const float buttonY = (titlebarHeight - buttonHeight) * 0.5f;
    const float startX = ImGui::GetWindowWidth() - (buttonWidth * 3 + buttonSpacing * 2 + 12);

    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));

    // Bouton Minimiser
    ImGui::SetCursorPos(ImVec2(startX, buttonY));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.2f, 0.22f, 0.24f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.17f, 0.19f, 1.0f));

    if (ImGui::Button("##minimize", ImVec2(buttonWidth, buttonHeight)))
    {
        glfwIconifyWindow(m_Window);
    }

    // Icône minimiser (ligne horizontale)
    {
        ImVec2 btnPos = ImGui::GetItemRectMin();
        ImVec2 btnSize = ImGui::GetItemRectSize();
        ImVec2 center = ImVec2(btnPos.x + btnSize.x * 0.5f, btnPos.y + btnSize.y * 0.5f);
        ImU32 lineColor = ImGui::IsItemHovered() ? IM_COL32(200, 200, 205, 255) : IM_COL32(160, 160, 165, 255);
        
        draw_list->AddLine(
            ImVec2(center.x - 6, center.y),
            ImVec2(center.x + 6, center.y),
            lineColor,
            2.0f
        );
    }

    // Bouton Maximiser/Restaurer
    ImGui::SetCursorPos(ImVec2(startX + buttonWidth + buttonSpacing, buttonY));
    if (ImGui::Button("##maximize", ImVec2(buttonWidth, buttonHeight)))
    {
        if (isMaximized)
            glfwRestoreWindow(m_Window);
        else
            glfwMaximizeWindow(m_Window);
    }

    // Icône maximiser/restaurer (carré)
    {
        ImVec2 maxBtnPos = ImGui::GetItemRectMin();
        ImVec2 maxBtnSize = ImGui::GetItemRectSize();
        ImVec2 maxCenter = ImVec2(maxBtnPos.x + maxBtnSize.x * 0.5f, maxBtnPos.y + maxBtnSize.y * 0.5f);
        ImU32 maxIconColor = ImGui::IsItemHovered() ? IM_COL32(200, 200, 205, 255) : IM_COL32(160, 160, 165, 255);
        
        if (isMaximized)
        {
            // Icône double carré pour "restaurer"
            draw_list->AddRect(
                ImVec2(maxCenter.x - 5, maxCenter.y - 3),
                ImVec2(maxCenter.x + 3, maxCenter.y + 5),
                maxIconColor,
                2.0f,
                0,
                2.0f
            );
            draw_list->AddRect(
                ImVec2(maxCenter.x - 3, maxCenter.y - 5),
                ImVec2(maxCenter.x + 5, maxCenter.y + 3),
                maxIconColor,
                2.0f,
                0,
                2.0f
            );
        }
        else
        {
            // Icône carré simple pour "maximiser"
            draw_list->AddRect(
                ImVec2(maxCenter.x - 6, maxCenter.y - 6),
                ImVec2(maxCenter.x + 6, maxCenter.y + 6),
                maxIconColor,
                2.0f,
                0,
                2.0f
            );
        }
    }

    ImGui::PopStyleColor(3);

    // Bouton Fermer
    ImGui::SetCursorPos(ImVec2(startX + (buttonWidth + buttonSpacing) * 2, buttonY));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.85f, 0.25f, 0.25f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.75f, 0.15f, 0.15f, 1.0f));

    if (ImGui::Button("##close", ImVec2(buttonWidth, buttonHeight)))
    {
        glfwSetWindowShouldClose(m_Window, GLFW_TRUE);
    }

    // Icône X
    {
        ImVec2 closeBtnPos = ImGui::GetItemRectMin();
        ImVec2 closeBtnSize = ImGui::GetItemRectSize();
        ImVec2 closeCenter = ImVec2(closeBtnPos.x + closeBtnSize.x * 0.5f, closeBtnPos.y + closeBtnSize.y * 0.5f);
        ImU32 closeColor = ImGui::IsItemHovered() ? IM_COL32(255, 255, 255, 255) : IM_COL32(180, 180, 185, 255);
        
        draw_list->AddLine(
            ImVec2(closeCenter.x - 5, closeCenter.y - 5),
            ImVec2(closeCenter.x + 5, closeCenter.y + 5),
            closeColor,
            2.0f
        );
        draw_list->AddLine(
            ImVec2(closeCenter.x + 5, closeCenter.y - 5),
            ImVec2(closeCenter.x - 5, closeCenter.y + 5),
            closeColor,
            2.0f
        );
    }

    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar(2);


    outTitlebarHeight = titlebarHeight;
}

void TitleBar::RenderMenubar()
{
    if (!m_MenubarCallback)
        return;

    const ImRect menuBarRect = { ImGui::GetCursorPos(), 
                                 { ImGui::GetContentRegionAvail().x + ImGui::GetCursorScreenPos().x, 
                                   ImGui::GetFrameHeightWithSpacing() } };

    ImGui::BeginGroup();
    if (UI::BeginMenubar(menuBarRect))
    {
        m_MenubarCallback();
    }
    UI::EndMenubar();
    ImGui::EndGroup();
}