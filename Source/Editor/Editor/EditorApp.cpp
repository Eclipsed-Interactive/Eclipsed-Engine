#include "EclipsedEngine/Application/Application.h"

#include "Views/ViewManager.h"
#include "Views/EditorViewRegistry.h"

#include "ImGui/imgui.h"

#include "MainMenuBar.h"
#include "ProjectManager.h"

#include "Core/PathManager.h"

#include "EditorLayout.h"
#include "ToolBar.h"
#include "StatusBar.h"
#include "DockSpace.h"
#include "EditorUI.h"

#include "Editor/Game/GameModuleManager.h"
#include "Reflection/Reflection.hpp"

#include "Serialization/Serialization.hpp"

#include "EclipsedEngine/Scenes/SceneManager.h"
#include "Editor/Common/EditorActions.h"
#include "EditorSettings.h"

#include "EclipsedEngine/PlayModeController.h"
#include "EclipsedEngine/EclipsedEngine.h"

#include <AssetSystem/AssetCache.h>

namespace Eclipse
{
	namespace Editor
	{
		class EditorApp : public Application
		{
			void OnPreInit() override;
			void OnInit() override;

			void OnUpdate() override;
			void OnBeginFrame() override;
			void OnPreBeginFrame() override;
			void OnEndFrame() override;

			void OnRender() override;
			void OnShutdown() override;
		};
	}
	
	Application* CreateApplication(int, char**) { return new Editor::EditorApp; }
}



namespace Eclipse::Editor
{
	void EditorApp::OnEndFrame()
	{
		EditorLayout::EndFrame();

		if (!PlayModeController::IsInPlaySession() && ImGui::IsMouseReleased(ImGuiMouseButton_Left))
		{
			SceneManager::CheckDirty();
		}
	}

	void EditorApp::OnRender()
	{
		MainMenuBar::Draw();
		ToolBar::Draw();
		StatusBar::Draw();
		DockSpace::Draw();
		EditorLayout::Draw();
	}

	void EditorApp::OnUpdate()
	{
		EditorLayout::Update();
	}

	void EditorApp::OnBeginFrame()
	{
		EditorActions::Update();
	}

	void EditorApp::OnPreBeginFrame()
	{
		AssetSystem::AssetCache::ProcessReloads();

		PlayModeController::ApplyMode();
	}

	void EditorApp::OnPreInit()
	{
		ProjectManager::LoadOrSelectProject();
	}

	void EditorApp::OnShutdown()
	{
		EditorLayout::Shutdown();
	}

	void EditorApp::OnInit()
	{
		ImGui::SetCurrentContext((ImGuiContext*)Engine::GetImGuiContext());

		//Assets::AssetImporter::ImportAssets(PathManager::GetEngineAssetsPath(), "Engine Assets");

		EditorUI::Init();
		EditorLayout::Init();

		GameModuleManager::TryCompileAndLoad();

		SceneManager::SetOnSceneChangeCallback([](GUID guid) {
			Settings::GetEditorSettings().lastActiveScene = guid.ToString();
			});

		if (Settings::GetEditorSettings().openLastActiveSceneOnStartup && !GameModuleManager::HasBuildErrors())
		{
			GUID guid;
			guid.FromString(Settings::GetEditorSettings().lastActiveScene);
			SceneManager::Load(guid);
		}
	}

}

