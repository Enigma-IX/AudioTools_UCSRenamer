#include "AppLayer.h"

#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "UI/Titlebar.h"

#include "Core/Application.h"
#include "Core/UI/UI.h"
#include "glad/gl.h"


void SetupModernOrangeStyle();

ImFont* Mainfont = nullptr;

std::unique_ptr<TitleBar> g_TitleBar;
bool g_TitleBarHovered = false;

AppLayer::AppLayer()
{
    //const float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());

    // ==================== ImGui Initialization ====================
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;   // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;       // Enable Docking
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;     // Enable Multi-Viewport / Platform Windows

	io.Fonts->Clear();
	io.Fonts->AddFontDefault();
	Mainfont = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/Arial.ttf",22);
	IM_ASSERT(Mainfont != nullptr);

    //ImGui::StyleColorsDark();
	SetupModernOrangeStyle();
    
    ImGuiStyle& style = ImGui::GetStyle();
    
    /*style.ScaleAllSizes(main_scale);            // Scale all sizes according to main monitor scale
    style.FontScaleDpi = main_scale;            // Set font scale according to main monitor scale
    */

	// IMPORTANT: Ajuster le style pour la titlebar custom
	if (Core::Application::Get().m_Specification.CustomTitlebar)
	{
		style.WindowPadding = ImVec2(1.0f, 1.0f);
		style.WindowBorderSize = 3.0f;
	}

    const char* glsl_version = "#version 460 core";
    ImGui_ImplGlfw_InitForOpenGL(Core::Application::Get().GetWindow()->GetHandle(), true);
    ImGui_ImplOpenGL3_Init(glsl_version);

	g_TitleBar = std::make_unique<TitleBar>(
		Core::Application::Get().GetWindow()->GetHandle(),
		Core::Application::Get().m_Specification.Name
	);

	g_TitleBar->SetMenubarCallback([]() {
		if (ImGui::BeginMenu("File"))
		{
			if (ImGui::MenuItem("Exit"))
			{
				Core::Application::Get().Stop();
			}
			ImGui::EndMenu();
		}
		if (ImGui::BeginMenu("Edit"))
		{
			ImGui::MenuItem("Undo", "CTRL+Z");
			ImGui::MenuItem("Redo", "CTRL+Y");
			ImGui::EndMenu();
		}
	});
}

AppLayer::~AppLayer()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void AppLayer::OnUpdate(float ts)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

	ImGui::PushFont(Mainfont);

	
	// Setup dockspace window avec titlebar custom
	ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;

	ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(viewport->Pos);
	ImGui::SetNextWindowSize(viewport->Size);
	ImGui::SetNextWindowViewport(viewport->ID);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
	window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;

	const bool isMaximized = glfwGetWindowAttrib(Core::Application::Get().GetWindow()->GetHandle(), GLFW_MAXIMIZED);

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, isMaximized ? ImVec2(6.0f, 6.0f) : ImVec2(1.0f, 1.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 3.0f);

	ImGui::PushStyleColor(ImGuiCol_MenuBarBg, ImVec4{ 0.0f, 0.0f, 0.0f, 0.0f });
	ImGui::Begin("DockSpaceWindow", nullptr, window_flags);
	ImGui::PopStyleColor();
	ImGui::PopStyleVar(2);

	ImGui::PopStyleVar(2);

	{
    	ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(50, 50, 50, 255));
    	if (!isMaximized)
    		UI::RenderWindowOuterBorders(ImGui::GetCurrentWindow());
    	ImGui::PopStyleColor();
	}

	// Render custom titlebar
	float titleBarHeight;
	g_TitleBar->Render(titleBarHeight, g_TitleBarHovered);
	Core::Application::Get().GetWindow()->SetTitleBarHovered(g_TitleBarHovered);
	ImGui::SetCursorPosY(titleBarHeight);

	// Dockspace
	ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle& style = ImGui::GetStyle();
	float minWinSizeX = style.WindowMinSize.x;
	style.WindowMinSize.x = 370.0f;
	ImGui::DockSpace(ImGui::GetID("MyDockspace"));
	style.WindowMinSize.x = minWinSizeX;

	ImGui::End();

	
    ImGui::Begin("Hello, ImGui!");
    ImGui::Text("This is some useful text.");

    ImGui::Checkbox("Demo Window", &show_demo_window);
    
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);
    
    ImGui::End();
	ImGui::PopFont();
    
    ImGui::Render();
}


void AppLayer::OnRender()
{
    // Clear screen
    int display_w, display_h;
    glfwGetFramebufferSize(Core::Application::Get().GetWindow()->GetHandle(), &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // ==================== Render ImGui ====================
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    ImGuiIO& io = ImGui::GetIO();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}

// ==================== Style Orange Ultra Moderne ====================
void SetupModernOrangeStyle()
{
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec4* colors = style.Colors;

	// ==================== Couleurs principales ====================
	const ImVec4 orange_primary = ImVec4(1.00f, 0.55f, 0.20f, 1.00f);    // Orange vif
	const ImVec4 orange_hover = ImVec4(1.00f, 0.65f, 0.30f, 1.00f);      // Orange clair au survol
	const ImVec4 orange_active = ImVec4(0.90f, 0.45f, 0.10f, 1.00f);     // Orange foncé actif
	const ImVec4 orange_dim = ImVec4(1.00f, 0.55f, 0.20f, 0.30f);        // Orange transparent
	
	const ImVec4 bg_dark = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);           // Noir profond
	const ImVec4 bg_medium = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);         // Gris très foncé
	const ImVec4 bg_light = ImVec4(0.16f, 0.16f, 0.16f, 1.00f);          // Gris foncé
	const ImVec4 bg_popup = ImVec4(0.10f, 0.10f, 0.10f, 0.98f);          // Background popups
	
	const ImVec4 border = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);            // Bordures subtiles
	const ImVec4 separator = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);         // Séparateurs
	
	const ImVec4 text_primary = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);      // Texte blanc cassé
	const ImVec4 text_disabled = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);     // Texte désactivé

	// ==================== Application des couleurs ====================
	
	// Fenêtres
	colors[ImGuiCol_WindowBg] = bg_medium;
	colors[ImGuiCol_ChildBg] = bg_dark;
	colors[ImGuiCol_PopupBg] = bg_popup;
	
	// Bordures
	colors[ImGuiCol_Border] = border;
	colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	
	// Barres de titre
	colors[ImGuiCol_TitleBg] = bg_dark;
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
	colors[ImGuiCol_TitleBgCollapsed] = bg_dark;
	
	// Menu bar
	colors[ImGuiCol_MenuBarBg] = bg_dark;
	
	// Texte
	colors[ImGuiCol_Text] = text_primary;
	colors[ImGuiCol_TextDisabled] = text_disabled;
	colors[ImGuiCol_TextSelectedBg] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.35f);
	
	// Frames (arrière-plans des inputs, etc.)
	colors[ImGuiCol_FrameBg] = bg_dark;
	colors[ImGuiCol_FrameBgHovered] = bg_light;
	colors[ImGuiCol_FrameBgActive] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
	
	// Boutons
	colors[ImGuiCol_Button] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.40f);
	colors[ImGuiCol_ButtonHovered] = orange_hover;
	colors[ImGuiCol_ButtonActive] = orange_active;
	
	// Headers (sections collapsibles)
	colors[ImGuiCol_Header] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.30f);
	colors[ImGuiCol_HeaderHovered] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.50f);
	colors[ImGuiCol_HeaderActive] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.70f);
	
	// Séparateurs
	colors[ImGuiCol_Separator] = separator;
	colors[ImGuiCol_SeparatorHovered] = orange_hover;
	colors[ImGuiCol_SeparatorActive] = orange_active;
	
	// Resize grip (coin pour redimensionner)
	colors[ImGuiCol_ResizeGrip] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.25f);
	colors[ImGuiCol_ResizeGripHovered] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.50f);
	colors[ImGuiCol_ResizeGripActive] = orange_primary;
	
	// Tabs
	colors[ImGuiCol_Tab] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.20f);
	colors[ImGuiCol_TabHovered] = orange_hover;
	colors[ImGuiCol_TabActive] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.60f);
	colors[ImGuiCol_TabUnfocused] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
	colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
	
	// Docking
	colors[ImGuiCol_DockingPreview] = ImVec4(orange_primary.x, orange_primary.y, orange_primary.z, 0.50f);
	colors[ImGuiCol_DockingEmptyBg] = bg_dark;
	
	// Checkboxes et radio buttons
	colors[ImGuiCol_CheckMark] = orange_primary;
	
	// Sliders
	colors[ImGuiCol_SliderGrab] = orange_primary;
	colors[ImGuiCol_SliderGrabActive] = orange_active;
	
	// Scrollbars
	colors[ImGuiCol_ScrollbarBg] = bg_dark;
	colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
	colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.40f, 0.40f, 1.00f);
	colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
	
	// Plot (graphiques)
	colors[ImGuiCol_PlotLines] = orange_primary;
	colors[ImGuiCol_PlotLinesHovered] = orange_hover;
	colors[ImGuiCol_PlotHistogram] = orange_primary;
	colors[ImGuiCol_PlotHistogramHovered] = orange_hover;
	
	// Tables
	colors[ImGuiCol_TableHeaderBg] = bg_light;
	colors[ImGuiCol_TableBorderStrong] = border;
	colors[ImGuiCol_TableBorderLight] = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
	colors[ImGuiCol_TableRowBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
	colors[ImGuiCol_TableRowBgAlt] = ImVec4(1.00f, 1.00f, 1.00f, 0.03f);
	
	// Drag and drop
	colors[ImGuiCol_DragDropTarget] = orange_primary;
	
	// Navigation (clavier/gamepad)
	colors[ImGuiCol_NavHighlight] = orange_primary;
	colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
	colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
	colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.60f);

	// ==================== Style moderne (arrondis, espacements) ====================
	
	style.WindowPadding = ImVec2(12.0f, 12.0f);
	style.FramePadding = ImVec2(8.0f, 4.0f);
	style.ItemSpacing = ImVec2(8.0f, 6.0f);
	style.ItemInnerSpacing = ImVec2(6.0f, 6.0f);
	style.IndentSpacing = 20.0f;
	style.ScrollbarSize = 14.0f;
	style.GrabMinSize = 12.0f;
	
	// Arrondis (corners)
	style.WindowRounding = 8.0f;
	style.ChildRounding = 6.0f;
	style.FrameRounding = 6.0f;
	style.PopupRounding = 6.0f;
	style.ScrollbarRounding = 12.0f;
	style.GrabRounding = 6.0f;
	style.TabRounding = 6.0f;
	
	// Bordures
	style.WindowBorderSize = 1.0f;
	style.ChildBorderSize = 1.0f;
	style.PopupBorderSize = 1.0f;
	style.FrameBorderSize = 0.0f;
	style.TabBorderSize = 0.0f;
	
	// Alignement du texte
	style.WindowTitleAlign = ImVec2(0.50f, 0.50f);  // Centre le titre
	style.ButtonTextAlign = ImVec2(0.50f, 0.50f);   // Centre le texte des boutons
	
	// Anti-aliasing
	style.AntiAliasedLines = true;
	style.AntiAliasedLinesUseTex = true;
	style.AntiAliasedFill = true;
}
