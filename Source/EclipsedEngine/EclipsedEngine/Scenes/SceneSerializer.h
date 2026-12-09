#pragma once

#include "EclipsedEngine.Core.hpp"

#include <AssetSystem/Assets/Types/Scene.h>
#include <string>
#include <vector>
#include "rapidjson/document.h"

namespace Eclipse
{
	struct SerializedObject
	{
		GUID guid;
		std::string json;
	};

	struct SerializedScene
	{
		std::string manifest;
		std::vector<SerializedObject> objects;
	};

	class GameObject;
	class SceneSerializer
	{
	public:
		static SerializedScene Serialize(GUID guid, bool pretty = false);

		static std::string SerializeObject(const GameObject* anObj, bool aIsPretty = false);

		static std::string SaveScene(bool pretty = false);
		static void LoadScene(Scene scene);
		static void LoadScene(const std::string& scene);
		static void LoadSnapshot(const std::string& snapshot);






	private:
		static void SaveSceneToJson(GUID guid, bool pretty = false);

		static void CollectGameObjects(rapidjson::Value& outComponents, rapidjson::Document::AllocatorType& anAlloc);
		static void CollectComponents(const GameObject* anObj, rapidjson::Value& outComponents, rapidjson::Document::AllocatorType& anAlloc);

	private:
		static void LoadSceneFromJson(std::string_view aJsonBlob);

		static void CollectEmbeddedObjects(const rapidjson::Value& aVal, std::vector<const rapidjson::Value*>& aOutObjects);
		static void ReadExternalStorage(const rapidjson::Value& aVal, const std::filesystem::path& anExternalPath, std::vector<rapidjson::Document>& aOutDocs, std::vector<const rapidjson::Value*>& aOutObjects);

		static void BuildObjects(const std::vector<const rapidjson::Value*>& someObjects);
		static void CreateGameObjects(const std::vector<const rapidjson::Value*>& someObjects);
		static void LinkParentsAndComponents(const std::vector<const rapidjson::Value*>& someObjects);
	};
}