#pragma once 

#include <Core/GUID.h>
#include <span>
#include "AssetSystem/Loading/IAssetLoader.h"
#include <AssetSystem/Assets/Data/FontData.hpp>

namespace Eclipse::AssetSystem
{
	struct AssetData;
	class FontLoader : public IAssetLoader
	{
	public:
		virtual ~FontLoader() = default;

		unsigned int GetMagic() const override { return 'EFNT'; }
		AssetData* Create() const override { return new FontData; }
		void Delete(AssetData* data) const override;
		bool Load(ArtifactReader& aReader, AssetData* aData) const override;
		bool Unload(AssetData* aData) const override;
	};
}