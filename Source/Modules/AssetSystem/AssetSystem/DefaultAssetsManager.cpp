#include "DefaultAssetsManager.h"

#include "Loading/AssetLoader.h"
#include <Assets/Types/Font.h>

namespace Eclipse::Assets
{
	namespace {
		Material TextMaterial;

		Material SpriteMaterial;
		Material InstancedSpriteMaterial;

		Material PixelPickMaterial;
		Material InstancedPixelPickMaterial;

		Font DefaultFont;
	}

	void CollectAllDefaultAssets()
	{
		TextMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Default_Text_Material.mat");

		SpriteMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Default_2D_Material.mat");
		InstancedSpriteMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Default_2D_Instance_Material.mat");

		PixelPickMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Editor/PixelPick_Material.mat");
		InstancedPixelPickMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Editor/Default_2D_Instance_PixelPicking_Material.mat");

		DefaultFont = AssetSystem::AssetLoader::Load<Font>("engine://Default/Fonts/Quicksand-Medium.ttf");
	}

	Material GetTextMaterial() { return TextMaterial; }

	Material GetSpriteMaterial() { return SpriteMaterial; }
	Material GetInstancedSpriteMaterial() { return InstancedSpriteMaterial; }

	Material GetPixelPickMaterial() { return PixelPickMaterial; }
	Material GetInstancedPixelPickMaterial() { return InstancedPixelPickMaterial; }

	Font GetFont() { return DefaultFont; }
}