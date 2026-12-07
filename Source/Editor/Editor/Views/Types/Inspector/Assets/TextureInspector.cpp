#include "TextureInspector.h"

#include "ImGui/ImGui.h"
#ifdef ECL_EDITOR

#include <AssetSystem/SupportedAssets.h>
#include "Core/MainSingleton.h"
namespace Eclipse::Editor
{
	bool TextureInspector::CanInspect(const InspectableTarget& target)
	{
		if (!std::holds_alternative<AssetTarget>(target)) return false;

		AssetTarget asset = std::get<AssetTarget>(target);
		const std::string extension = asset.extension().string();
		AssetSystem::AssetType type = AssetSystem::GetAssetTypeFromExtension(extension);

		return type == AssetSystem::AssetType::Texture;
	}

	void TextureInspector::Draw(const InspectableTarget& target)
	{
		AssetTarget asset = std::get<AssetTarget>(target);
		ImGui::Text(__FUNCDNAME__);
	}
}

#endif