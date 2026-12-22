#pragma once

#include "EclipsedEngine.Core.hpp"

#include <AssetSystem/Assets/Types/Scene.h>
#include <string>
#include <vector>
#include "rapidjson/document.h"

#include "SceneStorageType.hpp"

namespace Eclipse
{
	class GameObject;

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

	using OnObjectFn = std::function<void(std::string_view, const GameObject*)>;

	class SceneSerializer
	{
	public:
		static std::string SerializeExternal(GUID aGuid, OnObjectFn onObject, bool isPretty = false);
		static std::string SerializeEmbedded(GUID aGuid, bool isPretty = false);

		static void Load(Scene aScene);
		static void Load(std::string_view aJson);

	private:
		static void LoadExternal(const rapidjson::Document& aDoc);
		static void LoadEmbedded(const rapidjson::Document& aDoc);
	};
}