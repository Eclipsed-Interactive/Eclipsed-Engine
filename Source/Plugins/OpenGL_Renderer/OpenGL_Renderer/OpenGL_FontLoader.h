#pragma once

#include "Renderer/IFontLoader.h"

namespace Eclipse::AssetSystem
{
	class FontData;
}

namespace Eclipse::Graphics::OpenGL
{
	class OpenGL_FontLoader : public IFontLoader
	{
	public:
		bool LoadFont(std::vector<unsigned char>& StoredData, Eclipse::AssetSystem::FontData* anAssetData) override;
	};
}