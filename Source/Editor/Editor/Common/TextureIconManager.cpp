#include "TextureIconManager.h"

#include <fstream>
#include <Renderer/RendererManager.h>

namespace Eclipse::Editor
{
	void PreviewManager::Update()
	{
		for (auto it = ActivePreviews.begin(); it != ActivePreviews.end(); )
		{
			Preview& prev = *it;
			prev.lastFrameUsed++;

			if (prev.lastFrameUsed >= FramesToLive)
				it = ActivePreviews.erase(it);
			else
				++it;
		}
	}

	unsigned int PreviewManager::GetPreview(GUID aGuid)
	{
		if (const Preview* prev = TryGetPreviewData(aGuid))
			return prev->textureId;


		const Preview& preview = LoadPreview(aGuid);

		return preview.textureId;
	}

	const Preview& PreviewManager::GetPreviewData(GUID aGuid)
	{
		for (Preview& prev : ActivePreviews)
		{
			if (prev.guid == aGuid)
			{
				prev.lastFrameUsed = 0;
				return prev;
			}
		}

		return LoadPreview(aGuid);
	}

	const Preview* PreviewManager::TryGetPreviewData(GUID aGuid)
	{
		for (Preview& prev : ActivePreviews)
		{
			if (prev.guid == aGuid)
			{
				prev.lastFrameUsed = 0;
				return &prev;
			}
		}

		return nullptr;
	}

	const Preview& PreviewManager::LoadPreview(GUID aGuid)
	{
		Graphics::IRenderer& rend = Graphics::RendererManager::GetRenderer();
		Graphics::IGraphicsDevice* device = rend.GetDevice();

		const std::filesystem::path path = PathManager::GetArtifactsPath() / "Previews";
		Graphics::TextureDescription desc{};

		static const Preview EmptyPreview{ GUID{}, 0, 0, 0 };
		if (aGuid.IsEmpty())
			return EmptyPreview;

		const std::string guid = aGuid.ToString();
		const std::filesystem::path previewPath = path / (guid + ".preview");

		std::ifstream file(previewPath, std::ios::binary);
		if (!file)
			return EmptyPreview;

		file.read(reinterpret_cast<char*>(&desc.width), sizeof(int));
		file.read(reinterpret_cast<char*>(&desc.height), sizeof(int));
		file.read(reinterpret_cast<char*>(&desc.channels), sizeof(int));
		if (!file || desc.width <= 0 || desc.height <= 0 || desc.channels <= 0)
			return EmptyPreview;

		const int size = desc.width * desc.height * desc.channels;
		std::vector<Byte> bytes(size);
		file.read(reinterpret_cast<char*>(bytes.data()), size);
		if (!file)
			return EmptyPreview;

		Preview prev;
		prev.guid = aGuid;
		prev.textureId = device->CreateTexture(bytes, desc);
		prev.height = desc.height;
		prev.width = desc.width;

		ActivePreviews.push_back(prev);

		return ActivePreviews.back();
	}
}