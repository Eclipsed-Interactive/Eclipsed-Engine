#include "Application.h"
#include <Core/Profiling/ProfilerManager.h>

#include <EclipsedEngine/EclipsedEngine.h>

namespace Eclipse
{
	using namespace Profiler;

	void Application::Run()
	{
		ProfilerManager::BeginPhase(Phase::Init);
		{
			PROFILE_SCOPED;
			OnPreInit();
			Engine::Init();
			OnInit();
			Engine::LateInit();
		}
		ProfilerManager::EndPhase();

		while (!Engine::ShouldClose())
		{
			ProfilerManager::BeginPhase(Phase::Update);
			{
				PROFILE_SCOPED;
				OnPreBeginFrame();
				Engine::BeginFrame();
				OnBeginFrame();

				Engine::Update();
				OnUpdate();

				Engine::Render();
				OnRender();
			}

			ProfilerManager::EndPhase();

			Engine::LateRender();
			Engine::EndFrame();

			OnEndFrame();
		}

		Engine::Shutdown();
		OnShutdown();
	}
}