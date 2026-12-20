#include "Font.h"

#include <AssetSystem/Assets/Data/FontData.hpp>
#include <Renderer/RendererManager.h>

namespace Eclipse
{
	Font::Font(AssetSystem::AssetData* aData, GUID aGuid) : myGuid(aGuid), myData(reinterpret_cast<AssetSystem::FontData*>(aData))
	{
		if(myData) myData->IncreaseRefCount();
	}

	ASSET_ASSIGNMENT_OPERATORS_IMPL(Font);


	bool Font::IsReady() const
	{
		return myData != nullptr;
	}

	AssetSystem::FontData* Font::GetData()
	{
		return myData;
	}
}
