#pragma once

#include <vector>

#include "Core/Layer.h"
#include "UI/Panels/ImGuiPanel.h"


class ImGuiLayer : public Core::Layer
{
public:
	ImGuiLayer() {}
	virtual ~ImGuiLayer() override {}

	virtual void OnAttach() override;
	virtual void OnDetach() override;
	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;

	template<typename TPanel, typename... TArgs>
	requires(std::is_base_of_v<ImGuiPanel, TPanel>)
	TPanel* AddPanel(TArgs&&... args)
	{
		auto panel = std::make_unique<TPanel>(std::forward<TArgs>(args)...);
		panel->SetOwnerLayer(this);
		TPanel* panel_ptr = panel.get();
		m_Panels.push_back(std::move(panel));
		return panel_ptr;
	}

	template<typename TPanel>
	requires(std::is_base_of_v<ImGuiPanel, TPanel>)
	TPanel* GetPanel()
	{
		for (auto& panel : m_Panels)
		{
			if (auto casted = dynamic_cast<TPanel*>(panel.get()))
				return casted;
		}
		return nullptr;
	}
	

private:
	void BeginFrame();
	void EndFrame();
	void RenderDockspace();

private:
	std::vector<std::unique_ptr<ImGuiPanel>> m_Panels;

	friend class ImGuiPanel;
	
};
