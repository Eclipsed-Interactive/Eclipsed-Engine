#include "AssetSystem/MetaData/SceneMeta.h"

namespace Eclipse::AssetSystem
{
	void SceneMeta::SaveData(JsonWriter& writer) const
	{
		writer.Key("spriteRects");
		writer.String(isEmbedded ? "embedded" : "external");
	}

	void SceneMeta::LoadData(const rapidjson::Value& data)
	{
		if (data.HasMember("storage") && data["storage"].IsString())
		{
			const std::string storage = data["storage"].GetString();
			isEmbedded = storage == "embedded" ? true : false;
		}
	}
}
