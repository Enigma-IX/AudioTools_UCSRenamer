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

	template<typename TPanel>
	requires(std::is_base_of_v<ImGuiPanel, TPanel>)
	TPanel* AddPanel()
	{
		auto panel = std::make_unique<TPanel>();
		TPanel* ptr = panel.get();
		m_Panels.push_back(std::move(panel));
		return ptr;
	}

private:
	void BeginFrame();
	void EndFrame();
	void RenderDockspace();

private:
	std::vector<std::unique_ptr<ImGuiPanel>> m_Panels;

		friend class ImGuiPanel;
	
};
