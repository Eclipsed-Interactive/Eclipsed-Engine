#pragma once

#include "Renderer.Core.hpp"
#include <vector>


namespace Eclipse::AssetSystem
{
	class FontData;
}

namespace Eclipse::Graphics
{
	class RENDERER_API IFontLoader
	{
	public:
		virtual bool LoadFont(std::vector<unsigned char>& StoredData, Eclipse::AssetSystem::FontData* anAssetData) = 0;
	};
}