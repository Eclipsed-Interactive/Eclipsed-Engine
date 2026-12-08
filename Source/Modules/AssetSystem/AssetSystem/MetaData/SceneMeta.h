#pragma once

#include "AssetMeta.h"

#include <string>
#include <vector>

#include "Core/Math/RectSizePos.h"

namespace Eclipse::AssetSystem
{
	struct ASSETSYSTEM_API SceneMeta : public AssetMeta
	{
	public:
		MOVE(SceneMeta);

	public:
		bool isEmbedded = true;

	protected:
		void SaveData(JsonWriter& writer) const override;
		void LoadData(const rapidjson::Value& data) override;
	};
}
