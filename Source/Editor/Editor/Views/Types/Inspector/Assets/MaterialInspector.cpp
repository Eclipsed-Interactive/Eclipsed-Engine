#include "MaterialInspector.h"

#include "ImGui/ImGui.h"

#include "cereal/archives/json.hpp"
#include <fstream>
#include <vector>
#include <algorithm>

#include "Editor/Common/DragAndDrop.h"

#include <Core/MainSingleton.h>
#include <Core/PathManager.h>

#include <rapidjson/stringbuffer.h>
#include <rapidjson/prettywriter.h>
#include <rapidjson/document.h>

#include <Serialization/Serialization.hpp>

#include <AssetSystem/SupportedAssets.h>
#include <Editor/Views/Types/Inspector/InspectorFieldDrawer.h>

namespace Eclipse::Editor
{
	namespace
	{
		void SetGuid(rapidjson::Document& doc, const char* key, const GUID& guid)
		{
			const std::string str = guid.IsEmpty() ? "" : guid.ToString();
			rapidjson::Value val(str.c_str(), str.size(), doc.GetAllocator());

			if (auto it = doc.FindMember(key); it != doc.MemberEnd())
				it->value = val;
			else
				doc.AddMember(rapidjson::StringRef(key), val, doc.GetAllocator());
		}
	}

	bool MaterialInspector::CanInspect(const InspectableTarget& target)
	{
		if (!std::holds_alternative<AssetTarget>(target)) return false;

		AssetTarget asset = std::get<AssetTarget>(target);
		const std::string extension = asset.extension().string();
		AssetSystem::AssetType type = AssetSystem::GetAssetTypeFromExtension(extension);

		return type == AssetSystem::AssetType::Material;
	}

	void MaterialInspector::Draw(const InspectableTarget& target)
	{
		const AssetTarget& asset = std::get<AssetTarget>(target);

		ImGui::Text(asset.filename().stem().string().c_str());
		ImGui::Separator();

		if (asset != myLoadedPath)
		{
			myLoadedPath = asset;

			std::ifstream file(asset, std::ios::binary);
			std::string content{ std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };

			myDoc.Parse(content.c_str());
			if (myDoc.HasParseError() || !myDoc.IsObject()) myDoc.SetObject();

			myColor = { 1.f, 1.f, 1.f, 1.f };
			if (myDoc.HasMember("color") && myDoc["color"].IsObject())
				myColor = Serialization::FromJson<Math::Color>(myDoc["color"]);

			if (myDoc.HasMember("texture") && myDoc["texture"].IsString())
				textureGuid.FromString(myDoc["texture"].GetString());

			if (myDoc.HasMember("vertex_shader") && myDoc["vertex_shader"].IsString())
				vsGuid.FromString(myDoc["vertex_shader"].GetString());

			if (myDoc.HasMember("pixel_shader") && myDoc["pixel_shader"].IsString())
				psGuid.FromString(myDoc["pixel_shader"].GetString());
		}

		{
			bool changed = false;
			changed |= ImGui::ColorPicker4("Color", &myColor.r);
			changed |= InspectorFieldDrawer::DrawGuidField(textureGuid, DragAndDrop::dnd_id[Utilities::FileInfo::FileType_Texture]);
			changed |= InspectorFieldDrawer::DrawGuidField(psGuid, DragAndDrop::dnd_id[Utilities::FileInfo::FileType_PixelShader]);
			changed |= InspectorFieldDrawer::DrawGuidField(vsGuid, DragAndDrop::dnd_id[Utilities::FileInfo::FileType_VertexShader]);


			if (changed)
			{
				rapidjson::Value val = Serialization::ToJson<Math::Color>(myColor, myDoc.GetAllocator());
				if (auto it = myDoc.FindMember("color"); it != myDoc.MemberEnd())
					it->value = val;
				else
					myDoc.AddMember("color", val, myDoc.GetAllocator());

				SetGuid(myDoc, "texture", textureGuid);
				SetGuid(myDoc, "pixel_shader", psGuid);
				SetGuid(myDoc, "vertex_shader", vsGuid);

				rapidjson::StringBuffer buffer;
				rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(buffer);
				myDoc.Accept(writer);

				std::ofstream out(asset, std::ios::binary);
				out << buffer.GetString();
			}
		}
	}
}
