#pragma once

#include <Core/GUID.h>
#include "AssetSystem.Core.hpp"
#include "AssetSystem/AssetMacros.hpp"

namespace Eclipse
{
	namespace AssetSystem
	{
		struct AudioData;
		struct AssetData;
	}

	class ASSETSYSTEM_API AudioClip
	{
	public:
		AudioClip(AssetSystem::AssetData* aData, GUID aGuid);
		
		ASSET_ASSIGNMENT_OPERATORS_DECL(AudioClip);

	public:
		constexpr static unsigned int Magic = 'EAUD';

	public:
		void* GetAudio() const;

	public:
		[[nodiscard]] bool IsReady() const;
		[[nodiscard]] GUID GetGUID() const { return myGuid; }

	private:
		GUID myGuid;
		AssetSystem::AudioData* myData = nullptr;
	};
}