#pragma once

#include <Core/GUID.h>

#include "AssetSystem.Core.hpp"
#include "AssetSystem/ShaderType.h"
#include "AssetSystem/AssetMacros.hpp"

namespace Eclipse
{
	namespace AssetSystem
	{
		struct AssetData;
		struct ShaderData;
	}

	class ASSETSYSTEM_API Shader
	{
	public:
		Shader(AssetSystem::AssetData* aData, GUID aGuid);
		ASSET_ASSIGNMENT_OPERATORS_DECL(Shader);

	public:
		constexpr static unsigned int Magic = 'ESHA';

	public:
		unsigned int ShaderID() const;
		AssetSystem::ShaderType Type() const;

	public:
		bool IsReady() const;
		[[nodiscard]] GUID GetGUID() const { return myGuid; }

	private:
		GUID myGuid;
		AssetSystem::ShaderData* myData = nullptr;
	};
}