#pragma once
#include <imgui.h>

namespace UI::Styles
{
    namespace ModernOrangeTheme
    {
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
    }
}

