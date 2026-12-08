#include "SceneSerializer.h"

#include "Serialization/Serialization.hpp"

#include "ECS/ComponentManager.h"

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/filewritestream.h"
#include "rapidjson/prettywriter.h"

#include "Reflection/Runtime/ReflectionRegistry.h"

#include <fstream>
#include <vector>
#include <AssetSystem/Assets.h>
#include "SceneStorageType.hpp"

namespace Eclipse
{
	namespace
	{
		SceneStorageType ReadStorageType(const rapidjson::Document& doc)
		{
			if (doc.HasMember("storage") && doc["storage"].IsString())
			{
				const std::string storage = doc["storage"].GetString();
				return storage == "embedded" ? SceneStorageType::Embedded : SceneStorageType::External;
			}

			return SceneStorageType::Embedded;
		}

		std::filesystem::path ExternalDirTo(const rapidjson::Document& aDoc)
		{
			if (!aDoc.HasMember("name") && !aDoc["name"].IsString())
				throw std::runtime_error("No name is document");

			const std::string name = aDoc["name"].GetString();
			return PathManager::GetExternalAssetsPath() / "Scenes" / name;
		}

		template<typename TWriter>
		//void WriteGameobjects(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
		void WriteGameobjects(TWriter& writer)
		{
			for (auto& [id, obj] : ComponentManager::GetGameObjects())
			{
				writer.StartObject();

				writer.Key("name"); writer.String(obj->GetName().c_str());
				writer.Key("id"); writer.String(id.ToString().c_str());
				writer.Key("static"); writer.Bool(obj->GetIsStatic());

				if (GameObject* parent = obj->GetParent())
				{
					writer.Key("parent"); writer.String(parent->GetGUID().ToString().c_str());
				}

				writer.EndObject();
			}
		}

		template<typename TWriter>
		//void WriteComponents(rapidjson::PrettyWriter<rapidjson::StringBuffer>& writer)
		void WriteComponents(TWriter& writer)
		{

		}

		template<typename TWriter>
		void WriteScene(TWriter& writer, GUID guid, SceneStorageType storage)
		{
			std::filesystem::path fullpath;
			Assets::TryGetFull(guid, fullpath);
			const std::string name = fullpath.filename().stem().string();

			writer.StartObject();
			writer.Key("name"); writer.String(name.c_str());
			writer.Key("id");      writer.String(guid.ToString().c_str());
			writer.Key("storage"); writer.String(storage == SceneStorageType::Embedded ? "embedded" : "external");

			{
				writer.Key("objects");
				writer.StartArray();

				WriteGameobjects(writer);
				writer.EndArray();
			}

			{
				writer.Key("components");
				writer.StartArray();

				WriteComponents(writer);
				writer.EndArray();
			}

			writer.EndObject();
		}


	}

	void SceneSerializer::SaveSceneToJson(GUID guid, bool pretty)
	{
		using namespace rapidjson;

		SerializedScene scene;
		StringBuffer buffer;

		if (pretty)
		{
			PrettyWriter<StringBuffer> writer(buffer);
			WriteScene(writer, guid, SceneStorageType::Embedded);
		}
		else
		{
			//Writer<StringBuffer> writer(buffer);
			//WriteScene(writer, guid, SceneStorageType::Embedded);
		}
	}

	void SceneSerializer::CollectGameObjects(rapidjson::Value& outGameobjects, rapidjson::Document::AllocatorType& anAlloc)
	{
		for (auto& [id, obj] : ComponentManager::GetGameObjects())
		{

		}
	}

	void SceneSerializer::CollectComponents(const GameObject* anObj, rapidjson::Value& outComponents, rapidjson::Document::AllocatorType& anAlloc)
	{
	}

	void SceneSerializer::LoadSceneFromJson(std::string_view aJsonBlob)
	{
		using namespace rapidjson;

		Document d;
		d.Parse(aJsonBlob.data(), aJsonBlob.size());

		if (d.HasParseError())
			return; // Throw exception?

		if (!d.HasMember("objects") || !d["objects"].IsArray())
			return;

		std::string name = "Unknown name";
		if (d.HasMember("name") && d["name"].IsString())
			name = d["name"].GetString();

		std::vector<const Value*> objects;
		std::vector<Document> docs;

		switch (ReadStorageType(d))
		{
		case SceneStorageType::Embedded:
		{
			CollectEmbeddedObjects(d["objects"], objects);
		} break;

		case SceneStorageType::External:
		{
			ReadExternalStorage(d["objects"], ExternalDirTo(d), docs, objects);
		} break;
		}

		BuildObjects(objects);
	}

	void SceneSerializer::CollectEmbeddedObjects(const rapidjson::Value& aVal, std::vector<const rapidjson::Value*>& aOutObjects)
	{
	}

	void SceneSerializer::ReadExternalStorage(const rapidjson::Value& aVal, const std::filesystem::path& anExternalPath, std::vector<rapidjson::Document>& aOutDocs, std::vector<const rapidjson::Value*>& aOutObjects)
	{
	}

	void SceneSerializer::BuildObjects(const std::vector<const rapidjson::Value*>& someObjects)
	{
	}

	void SceneSerializer::CreateGameObjects(const std::vector<const rapidjson::Value*>& someObjects)
	{
	}

	void SceneSerializer::LinkParentsAndComponents(const std::vector<const rapidjson::Value*>& someObjects)
	{
	}









































































































	SerializedScene SceneSerializer::Serialize(GUID guid, bool pretty)
	{
		using namespace rapidjson;

		SerializedScene scene;

		constexpr int VERSION = 0;

		StringBuffer buffer;
		PrettyWriter<StringBuffer> writer(buffer);

		writer.StartObject();
		std::filesystem::path fullpath;
		Assets::TryGetFull(guid, fullpath);
		const std::string filename = fullpath.filename().stem().string();

		writer.Key("name"); writer.String(filename.c_str());
		writer.Key("id"); writer.String(guid.ToString().c_str());

		writer.Key("objects");
		writer.StartArray();
		for (auto& [falseid, gameobject] : ComponentManager::GetGameObjects())
		{
			writer.String(gameobject->GetGUID().ToString().c_str());
			scene.objects.push_back(SerializedObject{ .guid = gameobject->GetGUID(), .json = SerializeObject(gameobject) });
		}
		writer.EndArray();
		writer.EndObject();

		scene.manifest = buffer.GetString();

		return scene;
	}

	std::string SceneSerializer::SerializeObject(const GameObject* anObj, bool aIsPretty)
	{
		using namespace rapidjson;
		constexpr int VERSION = 0;

		StringBuffer buffer;
		PrettyWriter<StringBuffer> writer(buffer);

		writer.StartObject();
		const std::string guidStr = anObj->GetGUID().ToString();

		{ // Write all generic gameobject data
			writer.Key("id");	writer.String(guidStr.c_str());
			writer.Key("name"); writer.String(anObj->GetName().c_str());
			writer.Key("static"); writer.Bool(anObj->GetIsStatic());
			writer.Key("version"); writer.Int(VERSION);

			if (const GameObject* parent = anObj->GetParent())
			{
				writer.Key("parent"); writer.String(parent->GetGUID().ToString().c_str());
			}
		}

		writer.Key("components");
		writer.StartArray();
		{
			rapidjson::MemoryPoolAllocator<> alloc;

			for (const Component* comp : anObj->GetAllComponents())
			{
				const Reflection::TypeEntry& type = Reflection::ReflectionRegistry::GetType(comp->GetComponentName());

				writer.StartObject();
				writer.Key("component_type_str");
				writer.String(type.name.c_str());

				writer.Key("fields");
				writer.StartObject();
				for (auto& [name, field] : type.fields)
				{
					const void* fieldPtr = reinterpret_cast<const unsigned char*>(comp) + field.offset;
					rapidjson::Value val = Serialization::ToJson(field.type, fieldPtr, alloc);

					writer.Key(name.c_str());
					val.Accept(writer);
				}
				writer.EndObject();
				writer.EndObject();

				alloc.Clear();
			}
		}
		writer.EndArray();

		writer.EndObject();

		return buffer.GetString();
	}
}
