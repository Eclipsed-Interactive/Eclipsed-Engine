#include "AudioClipInspector.h"

#include "ImGui/ImGui.h"

#include "Core/MainSingleton.h"
#include <AssetSystem/SupportedAssets.h>

namespace Eclipse::Editor
{
	bool AudioClipInspector::CanInspect(const InspectableTarget& target)
	{
		if (!std::holds_alternative<AssetTarget>(target)) return false;

		AssetTarget asset = std::get<AssetTarget>(target);
		const std::string extension = asset.extension().string();
		AssetSystem::AssetType type = AssetSystem::GetAssetTypeFromExtension(extension);

		return type == AssetSystem::AssetType::Audio;
	}

	void AudioClipInspector::Draw(const InspectableTarget& target)
	{
		AssetTarget asset = std::get<AssetTarget>(target);
		ImGui::Text(__FUNCSIG__);


	}
}