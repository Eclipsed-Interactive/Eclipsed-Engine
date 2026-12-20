#include "FontImporter.h"

#include "AssetSystem/Import/ImportContext.h"

namespace Eclipse::AssetSystem
{
	bool FontImporter::Import(ImportContext& ctx) const
	{
		ArtifactWriter& writer = ctx.Out();

		std::ifstream in(ctx.GetPath(), std::ios::binary);
		if (!in) return false;

		std::stringstream ss;
		ss << in.rdbuf();
		const std::string BinaryString = ss.str();

		Size BinaryStringSize = BinaryString.size();

		writer.Write(&BinaryStringSize, sizeof(Size));
		writer.Write(BinaryString.c_str(), BinaryString.size());

		return true;
	}
}