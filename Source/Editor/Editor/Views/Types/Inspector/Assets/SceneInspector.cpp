#include "SceneInspector.h"
#include "ImGui/ImGui.h"

#include <AssetSystem/SupportedAssets.h>

#include <AssetSystem/Assets.h>
#include <AssetSystem/SourceRegistry.h>

#include <AssetSystem/MetaData/SceneMeta.h>

namespace Eclipse::Editor
{
	bool SceneInspector::CanInspect(const InspectableTarget& target)
	{
		if (!std::holds_alternative<AssetTarget>(target)) return false;

		AssetTarget asset = std::get<AssetTarget>(target);
		const std::string extension = asset.extension().string();
		AssetSystem::AssetType type = AssetSystem::GetAssetTypeFromExtension(extension);

		return type == AssetSystem::AssetType::Scene;
	}

	void SceneInspector::Draw(const InspectableTarget& target)
	{
		AssetTarget asset = std::get<AssetTarget>(target);

		GUID guid;
		if (!Assets::TryGetGuid(asset, guid)) return;

		AssetSystem::AssetMeta* meta = AssetSystem::SourceRegistry::TryGetMeta(guid);
		if (!meta) return;

		AssetSystem::SceneMeta* sceneMeta = reinterpret_cast<AssetSystem::SceneMeta*>(meta);

		ImGui::Text("Embedded");
		ImGui::SameLine();
		bool changed = ImGui::Checkbox("##is_scene_embedded", &sceneMeta->isEmbedded);

		if (changed)
		{
			sceneMeta->Save();
		}
	}
}