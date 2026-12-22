#include "SceneLoader.h"

#include <AssetSystem/Assets/Data/SceneData.hpp>
#include <Core/Standard/Core/Types.hpp>
#include "ArtifactHeader.h"

#include <Renderer/RendererManager.h>

namespace Eclipse::AssetSystem
{
	void SceneLoader::Delete(AssetData* data) const
	{
		if (!data) return;

		SceneData* tex = static_cast<SceneData*>(data);
		delete tex;

		tex = nullptr;
	}

	bool SceneLoader::Load(ArtifactReader& aReader, AssetData* aData) const
	{
		SceneData* scene = static_cast<SceneData*>(aData);

		if (!aReader.Read(&scene->isEmbedded, sizeof(bool))) return false;

		Size size = 0;
		if (!aReader.Read(&size, sizeof(Size))) return false;

		scene->json.resize(size);
		if (!aReader.Read(scene->json.data(), size)) return false;


		return true;
	}
	bool SceneLoader::Unload(AssetData* aData) const
	{
		SceneData* scene = static_cast<SceneData*>(aData);
		scene->json.clear();
		scene->json.shrink_to_fit();

		return true;
	}
}