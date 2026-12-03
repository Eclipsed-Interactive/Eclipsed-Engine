#pragma once

#include "Editor/Views/Types/Inspector/ITypeInspector.h"
#include <rapidjson/document.h>

namespace Eclipse::Editor {
	class MaterialInspector: public IInspector {
	public:
		MaterialInspector() = default;

		bool CanInspect(const InspectableTarget& target) override;
		void Draw(const InspectableTarget& target) override;

	private:
		std::filesystem::path myLoadedPath;
		rapidjson::Document myDoc;
		Math::Color myColor;
		GUID vsGuid;
		GUID psGuid;
		GUID textureGuid;
	};
}