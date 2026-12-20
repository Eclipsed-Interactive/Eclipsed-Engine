#pragma once

#include "AssetSystem.Core.hpp"

#include "Assets/Types/Material.h"
#include "Assets/Types/Texture.h"
#include "Assets/Types/Shader.h"
#include "Assets/Types/Font.h"

namespace Eclipse::Assets
{
	ASSETSYSTEM_API void CollectAllDefaultAssets();

	ASSETSYSTEM_API Material GetTextMaterial();

	ASSETSYSTEM_API Material GetSpriteMaterial();
	ASSETSYSTEM_API Material GetInstancedSpriteMaterial();

	ASSETSYSTEM_API Material GetPixelPickMaterial();
	ASSETSYSTEM_API Material GetInstancedPixelPickMaterial();

	ASSETSYSTEM_API Font GetFont();
}