#pragma once

#include "Renderer/IInstancedRenderer.h"


namespace Eclipse
{
	class TransformBuffer;
	class SpriteBuffer;

	class MaterialBuffer;
	class Texture;
}

namespace Eclipse::Graphics::OpenGL
{
	class OpenGL_InstancedRenderer : public IInstancedRenderer
	{
	public:
		void Init() override;
		void AddRenderObject(TransformBuffer* aTransformBuffer, SpriteBuffer* aSpriteBuffer, MaterialBuffer* aMaterial, Texture* aSprite, int PixelPickColor, bool* IsInFrustumGame, bool* IsInFrustumScene, int aZLayer) override;
		void ExecuteStaticRenderingBegin() override;
		void ExecuteStaticRenderingEnd() override;
		void ExecutePixelPickingStaticRenderingBegin() override;
		void ExecutePixelPickingStaticRenderingEnd() override;
		void ExecuteStaticRenderingForObject(Material* aMaterial, std::vector<InstancedRenderEntry>* RenderEntries) override;

		//Assets::Material myInstanceMaterial = {0};
	};
}