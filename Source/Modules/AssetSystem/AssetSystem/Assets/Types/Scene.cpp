#include "Scene.h"

#include <AssetSystem/Assets/Data/SceneData.hpp>
#include <Renderer/RendererManager.h>

namespace Eclipse
{
	ASSET_ASSIGNMENT_OPERATORS_IMPL(Scene);

	Scene::Scene(AssetSystem::AssetData* aData, GUID aGuid)
		: myGuid(aGuid), myData(reinterpret_cast<AssetSystem::SceneData*>(aData))
	{
		myData->IncreaseRefCount();
	}

	std::string_view Scene::GetJson() const
	{
		return myData->json;
	}

	bool Scene::IsEmbedded() const
	{
		return myData->isEmbedded;
	}

	bool Scene::IsReady() const
	{
		return myData != nullptr;
	}
}
