#include "EclipsedEngine/Application/Application.h"

namespace Eclipse
{
	Application* CreateApplication(int, char**) { return new Application; }
}