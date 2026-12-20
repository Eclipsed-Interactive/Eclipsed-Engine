#include "FontLoader.h"

#include <AssetSystem/Assets/Data/FontData.hpp>
#include <Core/Standard/Core/Types.hpp>

#include <Renderer/RendererManager.h>
#include "Renderer/IRenderer.h"

namespace Eclipse::AssetSystem
{
	void FontLoader::Delete(AssetData* data) const
	{
		if (!data) return;

		FontData* font = static_cast<FontData*>(data);
		delete font;

		font = nullptr;
	}

	bool FontLoader::Load(ArtifactReader& aReader, AssetData* aData) const
	{
		FontData* font = static_cast<FontData*>(aData);

		Size size = 0;
		aReader.Read(&size, sizeof(Size));

		std::vector<unsigned char> FileData(size);

		if (!aReader.Read(FileData.data(), size))
			return false;

		Eclipse::Graphics::IFontLoader* fontLoader = Eclipse::Graphics::RendererManager::GetRenderer().GetFontLoader();

		bool Success = fontLoader->LoadFont(FileData, font);

		if (!Success)
			throw("Font failed to load");

		return true;
	}

	bool FontLoader::Unload(AssetData* aData) const
	{
		FontData* font = static_cast<FontData*>(aData);
		if (!font) return false;

		//Graphics::IGraphicsDevice* device = Graphics::RendererManager::GetRenderer().GetDevice();
		//device->DeleteTexture(font->textureID);

		return true;
	}
}