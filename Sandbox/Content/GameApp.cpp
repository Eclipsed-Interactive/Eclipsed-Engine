#ifndef ECL_EDITOR

#include "EclipsedEngine/Application/Application.h"

namespace Eclipse
{
	class GameApp : public Application
	{

	};

	Application* CreateApplication(int, char**) { return new GameApp; }
}

#endif
