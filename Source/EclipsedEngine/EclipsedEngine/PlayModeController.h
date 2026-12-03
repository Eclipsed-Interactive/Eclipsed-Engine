#pragma once

#include "EclipsedEngine.Core.hpp"
#include <string>

namespace Eclipse
{
	enum class PlayMode
	{
		Playing,
		Paused,
		Stopped
	};

	class ECL_API PlayModeController
	{
	public:
		static PlayMode GetPlayMode();
		static void SetPlayMode(PlayMode playMode);

		static void Step();

		static void ApplyMode();

	private:
		static void EnterPlay();
		static void ExitPlay();
		static void Pause();
		static void Unpause();

	public:
		static bool ShouldTick();

		static bool IsPlaying();
		static bool IsPaused();
		static bool IsInPlaySession();

	private:
		static bool StepRequested;
		static PlayMode CurrentMode;
		static PlayMode RequestedMode;
		static PlayMode PreviousMode;

		static std::string SceneSnapshot;
	};
}