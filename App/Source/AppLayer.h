#pragma once

#include <stdint.h>

#include "Core/Layer.h"

class AppLayer : public Core::Layer
{
public:
	AppLayer();
	virtual ~AppLayer();

	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;
private:

	bool show_demo_window = true;	
};
