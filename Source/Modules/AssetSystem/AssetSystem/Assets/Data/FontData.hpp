#pragma once

#include "AssetData.h"

#include "Core/FontData.h"

#include "AssetSystem.Core.hpp"



namespace Eclipse::AssetSystem
{
	struct ASSETSYSTEM_API FontData : AssetData
	{
		InternalFont myFontData;
	};
}