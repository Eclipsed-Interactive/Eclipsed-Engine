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
		struct SceneData;
		struct AssetData;
	}

	class ASSETSYSTEM_API Scene
	{
	public:
		Scene(AssetSystem::AssetData* aData, GUID aGuid);
		ASSET_ASSIGNMENT_OPERATORS_DECL(Scene);

	public:
		constexpr static unsigned int Magic = 'ESCE';

	public:
		[[nodiscard]] std::string_view GetJson() const;
		[[nodiscard]] bool IsEmbedded() const;

	public:
		[[nodiscard]] bool IsReady() const;
		[[nodiscard]] GUID GetGUID() const { return myGuid; }

	private:
		GUID myGuid;
		AssetSystem::SceneData* myData = nullptr;
	};
}