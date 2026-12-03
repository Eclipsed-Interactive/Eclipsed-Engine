#pragma once

#include "EclipsedEngine.Core.hpp"

namespace Eclipse
{
	class ECL_API Application
	{
	public:
		virtual ~Application() = default;

	public:
		void Run();

	protected:
		virtual void OnPreInit() {}
		virtual void OnInit() {}
		
		virtual void OnBeginFrame() {}
		virtual void OnPreBeginFrame() {}
		virtual void OnEndFrame() {}
		
		virtual void OnUpdate() {}
		virtual void OnRender() {}
		virtual void OnShutdown() {}
	};

	Application* CreateApplication(int, char**);
}