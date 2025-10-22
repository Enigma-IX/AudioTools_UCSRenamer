#pragma once

#include "Layer.h"
#include "Window.h"

#include <glm/glm.hpp>

#include <string>
#include <memory>
#include <vector>
#include <set>

namespace Core {

	struct ApplicationSpecification
	{
		std::string Name = "Application";		
		bool CustomTitlebar = false;
		bool UseDockspace = true;
		WindowSpecification WindowSpec;
	};

	class Application
	{
	public:
		Application(const ApplicationSpecification& specification = ApplicationSpecification());
		~Application();

		void Run();
		void Stop();

		template<typename TLayer>
		requires(std::is_base_of_v<Layer, TLayer>)
		void PushLayer()
		{
			m_LayerStack.push_back(std::make_unique<TLayer>());
		}

		template<typename TLayer>
		requires(std::is_base_of_v<Layer, TLayer>)
		Layer* GetLayer()
		{
			for (const auto& layer : m_LayerStack)
			{
				if (auto casted = dynamic_cast<TLayer*>(layer.get()))
					return casted;
			}
			return nullptr;
		}
		std::shared_ptr<Window> GetWindow() const { return m_Window; }

		glm::vec2 GetFramebufferSize() const;

		static Application& Get();
		static float GetTime();
		ApplicationSpecification m_Specification;
	private:
		std::shared_ptr<Window> m_Window;
		bool m_Running = false;

		std::vector<std::unique_ptr<Layer>> m_LayerStack;

		friend class Layer;
	};

}