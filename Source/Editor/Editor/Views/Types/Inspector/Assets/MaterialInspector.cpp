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

namespace Eclipse::Editor
{
	bool MaterialInspector::CanInspect(const InspectableTarget& target)
	{
		if (!std::holds_alternative<AssetTarget>(target)) return false;

		AssetTarget asset = std::get<AssetTarget>(target);
		//return Assets::GetAssetTypeFromExtension(asset.extension().string()) == Assets::AssetType::Material;
		return true;
	}

	void MaterialInspector::Draw(const InspectableTarget& target)
	{
		const AssetTarget& asset = std::get<AssetTarget>(target);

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
		}

		{
			ImGui::Text("This is not completly done yet.");

			if (ImGui::ColorPicker4("Color", &myColor.r))
			{
				rapidjson::Value val = Serialization::ToJson<Math::Color>(myColor, myDoc.GetAllocator());
				if (auto it = myDoc.FindMember("color"); it != myDoc.MemberEnd())
					it->value = val;
				else
					myDoc.AddMember("color", val, myDoc.GetAllocator());
			}


			if (ImGui::IsItemDeactivatedAfterEdit())
			{
				rapidjson::StringBuffer buffer;
				rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(buffer);
				myDoc.Accept(writer);

				std::ofstream out(asset, std::ios::binary);
				out << buffer.GetString();
			}
		}
	}
}
