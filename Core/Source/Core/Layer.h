#pragma once

#include <memory>

#include "Event.h"

namespace Core {

	class Layer
	{
	public:
		virtual ~Layer() = default;
		
		virtual void OnAttach() {}
		virtual void OnDetach() {}

		virtual void OnEvent(Event& event) {}

		virtual void OnUpdate(float ts) {}
		virtual void OnRender() {}

		template<std::derived_from<Layer> TLayer, typename... TArgs>
		void TransitionTo(TArgs&&... args)
		{
			QueueTransition(std::make_unique<TLayer>(std::forward<TArgs>(args)...));
		}
	private:
		void QueueTransition(std::unique_ptr<Layer> toLayer);
	};

}