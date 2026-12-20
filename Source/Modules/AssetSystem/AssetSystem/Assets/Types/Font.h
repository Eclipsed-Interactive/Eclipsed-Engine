#pragma once

#include <Core/GUID.h>
#include "Core/Math/Vector/Vector2.h"
#include "Core/Math/RectSizePos.h"

#include "AssetSystem.Core.hpp"

#include "AssetSystem/AssetMacros.hpp"

namespace Eclipse
{
	namespace AssetSystem
	{
		struct FontData;
		struct AssetData;
	}

	class ASSETSYSTEM_API Font
	{
	public:
		Font(AssetSystem::AssetData* aData, GUID aGuid);

		ASSET_ASSIGNMENT_OPERATORS_DECL(Font);


	public:
		constexpr static unsigned int Magic = 'EFNT';

	public:
		[[nodiscard]] bool IsReady() const;
		[[nodiscard]] GUID GetGUID() const { return myGuid; }

		AssetSystem::FontData* GetData();

	private:
		GUID myGuid;
		AssetSystem::FontData* myData = nullptr;
	};
}