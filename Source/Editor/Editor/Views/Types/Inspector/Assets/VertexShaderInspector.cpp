#include "VertexShaderInspector.h"
#include "ImGui/ImGui.h"

#include <AssetSystem/SupportedAssets.h>

namespace Eclipse::Editor
{
	bool VertexShaderInspector::CanInspect(const InspectableTarget& target)
	{
		if (!std::holds_alternative<AssetTarget>(target)) return false;

		AssetTarget asset = std::get<AssetTarget>(target);
		const std::string extension = asset.extension().string();
		AssetSystem::AssetType type = AssetSystem::GetAssetTypeFromExtension(extension);

		return type == AssetSystem::AssetType::Shader;
	}

	void VertexShaderInspector::Draw(const InspectableTarget& target)
	{
		AssetTarget asset = std::get<AssetTarget>(target);
		ImGui::Text(__FUNCSIG__);
	}
}