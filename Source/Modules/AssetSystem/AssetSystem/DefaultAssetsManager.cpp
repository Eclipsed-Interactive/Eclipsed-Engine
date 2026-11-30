#include "DefaultAssetsManager.h"

#include "Loading/AssetLoader.h"

namespace Eclipse::Assets
{
	namespace {
		Material SpriteMaterial;
		Material InstancedSpriteMaterial;

		Material PixelPickMaterial;
		Material InstancedPixelPickMaterial;
	}

	void CollectAllDefaultAssets()
	{
		SpriteMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Default_2D_Material.mat");
		InstancedSpriteMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Default_2D_Instance_Material.mat");

		PixelPickMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Editor/PixelPick_Material.mat");
		InstancedPixelPickMaterial = AssetSystem::AssetLoader::Load<Material>("engine://Default/Materials/Editor/Default_2D_Instance_PixelPicking_Material.mat");
	}

	Material GetSpriteMaterial() { return SpriteMaterial; }
	Material GetInstancedSpriteMaterial() { return InstancedSpriteMaterial; }

	Material GetPixelPickMaterial() { return PixelPickMaterial; }
	Material GetInstancedPixelPickMaterial() { return InstancedPixelPickMaterial; }
}