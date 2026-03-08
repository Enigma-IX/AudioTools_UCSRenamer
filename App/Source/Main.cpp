#include "Core/Application.h"

#include "ImGuiLayer.h"

int main()
{
	Core::ApplicationSpecification appSpec;
	appSpec.Name = "Architecture";
	appSpec.WindowSpec.Width = 1920;
	appSpec.WindowSpec.Height = 1080;

	Core::Application application(appSpec);
	application.PushLayer<ImGuiLayer>();
	application.Run();
	application.PopLayer<ImGuiLayer>();
}
