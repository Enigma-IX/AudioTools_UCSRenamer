#include "Core/Application.h"

#include "AppLayer.h"

int main()
{
	Core::ApplicationSpecification appSpec;
	appSpec.Name = "AudioTool App";
	appSpec.WindowSpec.Width = 1920;
	appSpec.WindowSpec.Height = 1080;
	appSpec.CustomTitlebar = true;
	appSpec.UseDockspace = true;
	appSpec.WindowSpec.CustomTitlebar = false;
	appSpec.WindowSpec.CenterWindow = true;

	Core::Application application(appSpec);
	application.PushLayer<AppLayer>();
	application.Run();
}
