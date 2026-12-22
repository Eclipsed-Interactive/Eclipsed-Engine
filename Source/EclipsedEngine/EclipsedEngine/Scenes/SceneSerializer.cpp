#include "SceneSerializer.h"

#include "Serialization/Serialization.hpp"

#include "ECS/ComponentManager.h"

#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "rapidjson/filewritestream.h"
#include "rapidjson/prettywriter.h"
#include "Serialization/Serialization.hpp"
#include "Reflection/Runtime/ReflectionRegistry.h"
#include "Reflection/Attributes/Attributes.hpp"

#include <fstream>
#include <vector>
#include <map>
#include <AssetSystem/Assets.h>
#include "SceneStorageType.hpp"

using namespace rapidjson;

namespace
{
	template<typename TWriter>
	void WriteGameobject(TWriter& aWriter, const Eclipse::GameObject* anObj)
	{
		aWriter.StartObject();

		const std::string idStr = anObj->GetGUID().ToString();
		const std::string parentIdStr = anObj->GetParent() ? anObj->GetParent()->GetGUID().ToString() : "";
		const std::string name = anObj->GetName();

		aWriter.Key("id"); aWriter.String(idStr.c_str());
		aWriter.Key("name"); aWriter.String(name.c_str());
		aWriter.Key("parent"); aWriter.String(parentIdStr.c_str());
		aWriter.Key("static"); aWriter.Bool(anObj->GetIsStatic());
		aWriter.Key("enabled"); aWriter.Bool(anObj->Enabled());

		// TODO? Prefab data?

		aWriter.EndObject();
	}

	template<typename TWriter>
	void WriteEmbedded(TWriter& aWriter, Eclipse::GUID aGuid)
	{
		{ // Write gameobjects.

			aWriter.Key("gameobjects");
			aWriter.StartArray();

			for (auto& [id, ptr] : Eclipse::ComponentManager::GetGameObjects())
			{
				WriteGameobject(aWriter, ptr);
			}

			aWriter.EndArray();
		}

		{ // Write components
			aWriter.Key("components");
			aWriter.StartObject();

			 // Group all components before writing.
			std::vector<std::pair<std::string, std::vector<const Eclipse::Component*>>> compsByType;
			compsByType.push_back({ "Transform2D",{} });
			for (const auto& [priority, list] : Eclipse::ComponentManager::GetAllComponents())
			{
				for (const Eclipse::Component* comp : list)
				{
					const char* name = comp->GetComponentName();

					auto it = std::find_if(compsByType.begin(), compsByType.end(), [&](const auto& entry) {return entry.first == name; });
					if (it == compsByType.end()) it = compsByType.insert(compsByType.end(), { name,{} });

					it->second.push_back(comp);
				}
			}

			MemoryPoolAllocator<> alloc;
			for (const auto& [type, list] : compsByType)
			{
				if (list.empty()) continue;

				aWriter.Key(type.c_str());
				aWriter.StartArray();

				for (const Eclipse::Component* comp : list)
				{
					const Eclipse::Reflection::TypeEntry* type = Eclipse::Reflection::ReflectionRegistry::TryGetType(comp->GetComponentName());
					if (!type) continue;

					aWriter.StartObject();

					const std::string owner = comp->gameObject->GetGUID().ToString();
					aWriter.Key("owner"); aWriter.String(owner.c_str());

					for (const auto& [name, field] : type->fields)
					{
						const void* fieldPtr = reinterpret_cast<const unsigned char*>(comp) + field.offset;
						Value val = Eclipse::Serialization::ToJson(field.type, fieldPtr, alloc);

						aWriter.Key(name.c_str());
						val.Accept(aWriter);
					}

					aWriter.EndObject();

					alloc.Clear();
				}

				aWriter.EndArray();
			}
			aWriter.EndObject();
		}
	}

	template<typename TWriter>
	void WriteExternal(TWriter& aWriter, Eclipse::GUID aGuid, Eclipse::OnObjectFn onObject)
	{
		aWriter.Key("gameobjects");
		aWriter.StartArray();

		for (auto& [id, ptr] : Eclipse::ComponentManager::GetGameObjects())
		{
			aWriter.String(id.ToString().c_str(), 32);

			StringBuffer buffer;
			TWriter writer(buffer);

			writer.StartObject();

			writer.Key("gameobject");
			WriteGameobject(writer, ptr);

			writer.Key("components");
			writer.StartArray();

			MemoryPoolAllocator<> alloc;
			for (const Eclipse::Component* comp : Eclipse::ComponentManager::GetComponents(id))
			{
				const Eclipse::Reflection::TypeEntry* type = Eclipse::Reflection::ReflectionRegistry::TryGetType(comp->GetComponentName());
				if (!type) continue;

				writer.StartObject();
				writer.Key("component_type_str"); writer.String(type->name.c_str());

				writer.Key("fields");
				writer.StartObject();
				for (const auto& [name, field] : type->fields)
				{
					const void* fieldPtr = reinterpret_cast<const unsigned char*>(comp) + field.offset;
					Value val = Eclipse::Serialization::ToJson(field.type, fieldPtr, alloc);

					writer.Key(name.c_str());
					val.Accept(writer);
				}
				writer.EndObject();
				writer.EndObject();

				alloc.Clear();
			}
			writer.EndArray();
			writer.EndObject();

			const std::string json = std::string(buffer.GetString(), buffer.GetLength());
			onObject(json, ptr);
		}

		aWriter.EndArray();
	}

	template<typename TWriter>
	void WriteScene(TWriter& aWriter, Eclipse::GUID aGuid, Eclipse::OnObjectFn onObject, Eclipse::SceneStorageType storage)
	{
		aWriter.StartObject();

		std::filesystem::path path;
		Eclipse::Assets::TryGetFull(aGuid, path);

		aWriter.Key("name"); aWriter.String(path.stem().string().c_str());
		aWriter.Key("id"); aWriter.String(aGuid.ToString().c_str(), 32);
		aWriter.Key("storage"); aWriter.String(storage == Eclipse::SceneStorageType::Embedded ? "embedded" : "external");

		switch (storage)
		{
		case Eclipse::SceneStorageType::Embedded: WriteEmbedded(aWriter, aGuid);
			break;
		case Eclipse::SceneStorageType::External: WriteExternal(aWriter, aGuid, onObject);
			break;
		}

		aWriter.EndObject();
	}
}

namespace Eclipse
{
	std::string SceneSerializer::SerializeExternal(GUID aGuid, OnObjectFn onObject, bool isPretty)
	{
		StringBuffer buffer;
		if (isPretty)
		{
			PrettyWriter<StringBuffer> writer(buffer);
			WriteScene(writer, aGuid, onObject, SceneStorageType::External);
		}
		else
		{
			Writer<StringBuffer> writer(buffer);
			WriteScene(writer, aGuid, onObject, SceneStorageType::External);
		}

		return std::string(buffer.GetString(), buffer.GetLength());
	}

	std::string SceneSerializer::SerializeEmbedded(GUID aGuid, bool isPretty)
	{
		StringBuffer buffer;
		if (isPretty)
		{
			PrettyWriter<StringBuffer> writer(buffer);
			WriteScene(writer, aGuid, nullptr, SceneStorageType::Embedded);
		}
		else
		{
			Writer<StringBuffer> writer(buffer);
			WriteScene(writer, aGuid, nullptr, SceneStorageType::Embedded);
		}

		return std::string(buffer.GetString(), buffer.GetLength());
	}

	void SceneSerializer::Load(Scene aScene)
	{
		rapidjson::Document doc;

		const std::string_view json = aScene.GetJson();
		doc.Parse(json.data(), json.size());
		if (doc.HasParseError() || !doc.IsObject())
		{
			// Log why scene failed to open.
			return;
		}

		if (aScene.IsEmbedded())
		{
			LoadEmbedded(doc);
		}
		else
		{
			LoadExternal(doc);
		}
	}

	void SceneSerializer::Load(std::string_view aJson)
	{
		rapidjson::Document doc;

		doc.Parse(aJson.data(), aJson.size());
		if (doc.HasParseError() || !doc.IsObject())
		{
			// Log why scene failed to open.
			return;
		}

		bool isEmbedded = false;
		if (doc.HasMember("storage") && doc["storage"].IsString()) isEmbedded = (std::string(doc["storage"].GetString()) == "embedded" ? true : false);

		if (isEmbedded)
		{
			LoadEmbedded(doc);
		}
		else
		{
			LoadExternal(doc);
		}
	}

	namespace
	{
		void LoadExternalComponents(const GameObject* obj, const rapidjson::Value& comps)
		{
			if (!comps.IsArray()) return;

			for (const auto& comp : comps.GetArray())
			{
				if (!comp.IsObject()) continue;

				auto typeIt = comp.FindMember("component_type_str");
				auto fieldsIt = comp.FindMember("fields");
				if (typeIt == comp.MemberEnd() || !typeIt->value.IsString()) continue;
				if (fieldsIt == comp.MemberEnd() || !fieldsIt->value.IsObject()) continue;

				const char* type = typeIt->value.GetString();
				const rapidjson::Value& fields = fieldsIt->value;

				const Reflection::TypeEntry* reflectedType = Reflection::ReflectionRegistry::TryGetType(type);
				Component* Comp = ComponentManager::AddComponent(obj->GetGUID(), reflectedType->createAtAddress, reflectedType->size);

				for (auto field = fields.MemberBegin(); field != fields.MemberEnd(); ++field)
				{
					const char* fieldName = field->name.GetString();
					const rapidjson::Value& fieldValue = field->value;

					const Reflection::FieldEntry& fieldEntry = Reflection::ReflectionRegistry::GetField(type, fieldName);

					unsigned char* data = reinterpret_cast<unsigned char*>(Comp) + fieldEntry.offset;

					Serialization::FromJson(fieldEntry.type, reinterpret_cast<void*>(data), field->value);
					if (const Reflection::OnChange* onChange = fieldEntry.attributeContainer.TryGet<Reflection::OnChange>())
						onChange->event(Comp);
				}
			}
		}

		GameObject* LoadExternalGameobject(const rapidjson::Value& obj, std::unordered_map<GUID, GUID, GUIDHash>& outObjToParents)
		{
			if (!obj.IsObject()) return nullptr;
			if (!obj.HasMember("id") || !obj["id"].IsString()) return nullptr;
			if (!obj.HasMember("parent") || !obj["parent"].IsString()) return nullptr;
			if (!obj.HasMember("static") || !obj["static"].IsBool()) return nullptr;
			if (!obj.HasMember("enabled") || !obj["enabled"].IsBool()) return nullptr;

			GUID id;
			id.FromString(obj["id"].GetString());

			GUID parent;
			parent.FromString(obj["parent"].GetString());

			if (!parent.IsEmpty())
				outObjToParents[id] = parent;

			const bool isStatic = obj["static"].GetBool();
			const bool isEnabled = obj["enabled"].GetBool();

			GameObject* newObj = ComponentManager::CreateGameObject(id);
			newObj->Enable(isEnabled);
			newObj->SetIsStatic(isStatic);

			if (obj.HasMember("name") && obj["name"].IsString())
				newObj->SetName(obj["name"].GetString());

			return newObj;
		}
	}

	void SceneSerializer::LoadExternal(const rapidjson::Document& aDoc)
	{
		if (aDoc.HasMember("gameobjects") && aDoc["gameobjects"].IsArray())
		{
			auto it = aDoc.FindMember("gameobjects");
			if (it != aDoc.MemberEnd() && it->value.IsArray())
			{
				std::unordered_map<GUID, GUID, GUIDHash> objectToParent;
				for (const auto& object : aDoc["gameobjects"].GetArray())
				{
					const std::string objectId = object.GetString();

					std::filesystem::path path = PathManager::GetExternalAssetsPath() / "Scenes" / aDoc["name"].GetString() / objectId;
					std::ifstream file(path, std::ios::binary);

					std::stringstream ss;
					ss << file.rdbuf();
					const std::string json = ss.str();

					rapidjson::Document doc;
					doc.Parse(json.c_str());
					if (doc.HasParseError())
					{
						// Log errors reading file
						continue;
					}

					auto go = doc.FindMember("gameobject");
					if (go == doc.MemberEnd() || !go->value.IsObject())
						continue;

					GameObject* obj = LoadExternalGameobject(go->value, objectToParent);


					auto comps = doc.FindMember("components");
					if (comps == doc.MemberEnd() || !comps->value.IsArray())
						continue;

					LoadExternalComponents(obj, comps->value);
				}

				for (const auto& [obj, parent] : objectToParent)
				{
					GameObject* child = ComponentManager::GetGameObject(obj);
					GameObject* parentObj = ComponentManager::GetGameObject(parent);
					if (child && parentObj)
						child->SetParent(parentObj);
				}
			}
		}
	}



	namespace
	{
		void LoadEmbeddedGameobject(const rapidjson::Value& gameobjects)
		{
			std::unordered_map<GUID, GUID, GUIDHash> objectToParent;
			for (const auto& go : gameobjects.GetArray())
			{
				if (!go.HasMember("id") && !go["id"].IsString()) continue;
				if (!go.HasMember("name") && !go["name"].IsString()) continue;
				if (!go.HasMember("parent") && !go["parent"].IsString()) continue;
				if (!go.HasMember("static") && !go["static"].IsBool()) continue;
				if (!go.HasMember("enabled") && !go["enabled"].IsBool()) continue;

				GUID id;
				id.FromString(go["id"].GetString());

				GUID parent;
				parent.FromString(go["parent"].GetString());

				if (!parent.IsEmpty())
					objectToParent[id] = parent;

				const std::string name = go["name"].GetString();
				const bool isStatic = go["static"].GetBool();
				const bool isEnabled = go["enabled"].GetBool();

				GameObject* obj = ComponentManager::CreateGameObject(id);
				obj->SetName(name);
				obj->Enable(isEnabled);
				obj->SetIsStatic(isStatic);
			}

			for (const auto& [obj, parent] : objectToParent)
				ComponentManager::GetGameObject(obj)->SetParent(ComponentManager::GetGameObject(parent));
		}

		void LoadEmbeddedComponents(const rapidjson::Value& gameobjects)
		{
			for (auto compType = gameobjects.MemberBegin(); compType != gameobjects.MemberEnd(); ++compType)
			{
				if (!compType->value.IsArray()) continue;

				const std::string type = compType->name.GetString();

				for (const rapidjson::Value& comp : compType->value.GetArray())
				{
					GUID owner;
					owner.FromString(comp["owner"].GetString());

					const Reflection::TypeEntry* reflectedType = Reflection::ReflectionRegistry::TryGetType(type);

					Component* Comp = ComponentManager::AddComponent(owner, reflectedType->createAtAddress, reflectedType->size);

					for (auto field = comp.MemberBegin(); field != comp.MemberEnd(); ++field)
					{
						const char* fieldName = field->name.GetString();
						const rapidjson::Value& fieldValue = field->value;

						if (std::strcmp(fieldName, "owner") == 0)
							continue;

						const Reflection::FieldEntry& fieldEntry = Reflection::ReflectionRegistry::GetField(type, fieldName);

						unsigned char* data = reinterpret_cast<unsigned char*>(Comp) + fieldEntry.offset;

						Serialization::FromJson(fieldEntry.type, reinterpret_cast<void*>(data), field->value);
						if (const Reflection::OnChange* onChange = fieldEntry.attributeContainer.TryGet<Reflection::OnChange>())
							onChange->event(Comp);
					}
				}
			}
		}
	}

	void SceneSerializer::LoadEmbedded(const rapidjson::Document& aDoc)
	{
		if (aDoc.HasMember("gameobjects") && aDoc["gameobjects"].IsArray())
		{
			auto it = aDoc.FindMember("gameobjects");
			if (it != aDoc.MemberEnd() && it->value.IsArray())
			{
				LoadEmbeddedGameobject(it->value);
			}
		}

		if (aDoc.HasMember("components") && aDoc["components"].IsObject())
		{
			auto comps = aDoc.FindMember("components");
			if (comps != aDoc.MemberEnd() && comps->value.IsObject())
			{
				LoadEmbeddedComponents(comps->value);
			}
		}
	}
}