#include "OpenGL_FontLoader.h"

#include "FreeType/ft2build.h"
#include FT_FREETYPE_H

#include <OpenGL/glad/glad.h>

#include "Core/MainSingleton.h"
#include "AssetSystem/Helper/TextManager.h"

#include "AssetSystem/Assets/Data/FontData.hpp"

namespace Eclipse::Graphics::OpenGL
{
	bool OpenGL_FontLoader::LoadFont(std::vector<unsigned char>& StoredData, Eclipse::AssetSystem::FontData* anAssetData)
	{
		Eclipse::AssetSystem::FontData* data = reinterpret_cast<Eclipse::AssetSystem::FontData*>(anAssetData);

		FT_Library freetype = MainSingleton::GetInstance<TextManager>().freeType;

		FT_Face face;
		if (FT_New_Memory_Face(freetype, reinterpret_cast<const FT_Byte*>(StoredData.data()), StoredData.size(), 0, &face))
		{
			LOG_ERROR("Failed to load font correctly");
			return false;
		}

		FT_Set_Pixel_Sizes(face, 0, 200);

		data->myFontData.ResizeFontTextureSize(128);

		for (int i = 0; i < 128; i++)
		{
			char characterChar = (char)i;
			if (FT_Load_Char(face, characterChar, FT_LOAD_RENDER))
			{
				LOG_ERROR((("Failed to load character: ") + std::string(&characterChar)).c_str());
				return false;
			}

			if (face->glyph->bitmap.buffer == 0)
				continue;

			unsigned texture;
			glGenTextures(1, &texture);
			glBindTexture(GL_TEXTURE_2D, texture);
			glTexImage2D(
				GL_TEXTURE_2D,
				0,
				GL_RED,
				face->glyph->bitmap.width,
				face->glyph->bitmap.rows,
				0,
				GL_RED,
				GL_UNSIGNED_BYTE,
				face->glyph->bitmap.buffer
			);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

			data->myFontData.GetCharTexture(characterChar) = {
				texture,
				Math::Vector2i(face->glyph->bitmap.width, face->glyph->bitmap.rows),
				Math::Vector2i(face->glyph->bitmap_left, face->glyph->bitmap_top),
				face->glyph->advance.x
			};
		}

		data->myFontData.SetBiggestCharacterHeight((float)(face->max_advance_height >> 6) * 0.01f);

		FT_Done_Face(face);

		return true;
	}
}