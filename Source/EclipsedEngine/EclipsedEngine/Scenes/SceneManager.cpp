#include "SceneManager.h"

#include "AssetSystem/Assets/Types/Scene.h"
#include <AssetSystem/SourceRegistry.h>
#include <AssetSystem/MetaData/SceneMeta.h>
#include "Core/MainSingleton.h"

#include "SceneSerializer.h"
#include "Core/PathManager.h"

#include "Physics/PhysicsEngine.h"
#include "Renderer/RenderCommands/CommandList.h"

#include "ECS/ComponentManager.h"

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/filewritestream.h"
#include "rapidjson/prettywriter.h"

#include <AssetSystem/Assets.h>
#include <fstream>
#include "Renderer/RendererManager.h"
#include "Renderer/IRenderer.h"

namespace Eclipse
{
	std::string SceneManager::CaptureSnapshot()
	{
		return SceneSerializer::SerializeEmbedded(ActiveScene.GetGUID());
	}

	void SceneManager::RestoreSnapshot(const std::string& snapshot)
	{
		Clear();

		PhysicsEngine::InitWorld();

		SceneSerializer::Load(snapshot);
	}

	void SceneManager::UnloadActive()
	{
		ActiveScene = {};

		Clear();
	}

	void SceneManager::Clear()
	{
		Graphics::CommandListManager* commandListManager = Graphics::RendererManager::GetRenderer().GetCommandListManager();
		commandListManager->ResetAllCommandLists();

		ComponentManager::Clear();

		PhysicsEngine::CleanUp();
	}

	void SceneManager::SetOnSceneChangeCallback(std::function<void(GUID guid)> callBack)
	{
		onSceneChangeCallback = callBack;
	}

	void SceneManager::ReloadActive()
	{
		Scene scene = ActiveScene;

		UnloadActive();
		Load(scene);
	}

	void SceneManager::SaveExternal()
	{


	}

	void SceneManager::SaveActive()
	{
		using namespace rapidjson;

		if (!ActiveScene.IsReady())
			return;

		AssetSystem::AssetMeta* meta = AssetSystem::SourceRegistry::TryGetMeta(ActiveScene.GetGUID());
		AssetSystem::SceneMeta* sceneMeta = reinterpret_cast<AssetSystem::SceneMeta*>(meta);

		std::string scene = "";
		if (sceneMeta->isEmbedded)
		{
			scene = SceneSerializer::SerializeEmbedded(ActiveScene.GetGUID(), true);
		}
		else
		{
			std::filesystem::path objectsPath = PathManager::GetExternalAssetsPath() / "Scenes" / sceneMeta->SourcePath().stem().string();
			std::filesystem::remove_all(objectsPath);
			std::filesystem::create_directories(objectsPath);

			auto onObject = [objectsPath](std::string_view json, const GameObject* gameobject) {
				std::ofstream file(objectsPath / gameobject->GetGUID().ToString(), std::ios::binary);
				file << json;
				};

			scene = SceneSerializer::SerializeExternal(ActiveScene.GetGUID(), onObject, true);
		}

		std::filesystem::path path;
		if (!Assets::TryGetFull(ActiveScene.GetGUID(), path))
		{
			return;
		}

		onSceneChangeCallback(ActiveScene.GetGUID());

		std::ofstream file(path, std::ios::binary);
		if (!file)
		{
			throw std::runtime_error("The file failed to open.");
		}

		file << scene;
		file.close();
	}


	void SceneManager::Load(const char* path)
	{
		std::filesystem::path fullpath = "";

		if (std::filesystem::exists(path))
		{
			fullpath = path;
		}
		else
		{
			fullpath = PathManager::GetAssetsPath() / path;
			fullpath.replace_extension(".scene");
		}

		UnloadActive();
		SetActiveSceneType(SceneType::World);
		PhysicsEngine::InitWorld();
		//
		//		Assets::AssetDatabase& database = MainSingleton::GetInstance<Assets::AssetDatabase>();
		//		const GUID guid = database.GetGUIDFromFullPath(fullpath);
				//ActiveScene = Assets::AssetManager::Load<Assets::Scene>(guid);
		//		onSceneChangeCallback(guid);
		//
		//		SceneSerializer::LoadScene(ActiveScene);
		//
		//#ifdef ECL_EDITOR
		//		MarkClean();
		//#endif
	}

	void SceneManager::Load(Scene scene)
	{
		UnloadActive();
		SetActiveSceneType(SceneType::World);
		PhysicsEngine::InitWorld();

		onSceneChangeCallback(scene.GetGUID());

		ActiveScene = scene;
		SceneSerializer::Load(ActiveScene);

#ifdef ECL_EDITOR
		MarkClean();
#endif
	}

	void SceneManager::Load(GUID guid)
	{
		try
		{
			Scene scene = Assets::Load<Scene>(guid);

			UnloadActive();
			SetActiveSceneType(SceneType::World);
			PhysicsEngine::InitWorld();

			onSceneChangeCallback(guid);
			ActiveScene = scene;

			SceneSerializer::Load(ActiveScene);

#ifdef ECL_EDITOR
			MarkClean();
#endif
		}
		catch (...)
		{
			// Scene dont exist.
		}
	}

	void SceneManager::SetActiveSceneType(SceneType type)
	{
		ActiveSceneType = type;
	}

	SceneManager::SceneType SceneManager::GetActiveSceneType()
	{
		return ActiveSceneType;
	}

	unsigned SceneManager::GetActivePrefab()
	{
		return ActivePrefabEditSceneID;
	}

	Scene SceneManager::GetActive()
	{
		return ActiveScene;
	}
}
