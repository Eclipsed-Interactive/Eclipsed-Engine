#include "PrefabInspector.h"
#include <AssetSystem/SupportedAssets.h>
#include "ImGui/ImGui.h"

namespace Eclipse::Editor
{
	bool PrefabInspector::CanInspect(const InspectableTarget& target)
	{
		if (!std::holds_alternative<AssetTarget>(target)) return false;

		AssetTarget asset = std::get<AssetTarget>(target);
		const std::string extension = asset.extension().string();
		AssetSystem::AssetType type = AssetSystem::GetAssetTypeFromExtension(extension);

		return type == AssetSystem::AssetType::Prefab;
	}

	void PrefabInspector::Draw(const InspectableTarget& target)
	{
		AssetTarget asset = std::get<AssetTarget>(target);
		ImGui::Text(__FUNCSIG__);
	}
}