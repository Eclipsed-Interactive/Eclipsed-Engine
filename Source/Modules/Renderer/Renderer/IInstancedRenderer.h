#pragma once

#include <vector>
#include <unordered_map>

#include "Core/GUID.h"

#include "Core/Math/Vector/Vector2.h"



namespace Eclipse
{
	class BaseRenderComponent;

	class TransformBuffer;
	class SpriteBuffer;

	class MaterialBuffer;
	class Texture;

	class Material;
}

namespace Eclipse::Graphics
{
	struct InstancedRenderObject
	{
		SpriteBuffer* SpriteBuffer;

		bool* IsInFrustumGame;
		bool* IsInFrustumScene;

		Sprite::InstanceTransform InstanceTransform;
	};

	class IInstancedRenderer
	{
	public:
		struct InstancedRenderEntry
		{
			int ZLayer;

			MaterialBuffer* MaterialBuffer;
			Texture* Sprite;

			std::vector<InstancedRenderObject> RenderObjects;
		};

		virtual void Init() = 0;
		virtual void AddRenderObject(TransformBuffer* aTransformBuffer, SpriteBuffer* aSpriteBuffer, MaterialBuffer* aMaterial, Texture* aSprite, int PixelPickColor, bool* IsInFrustumGame, bool* IsInFrustumScene, int aZLayer) = 0;
		virtual void ExecuteStaticRenderingBegin() = 0;
		virtual void ExecuteStaticRenderingEnd() = 0;
		virtual void ExecutePixelPickingStaticRenderingBegin() = 0;
		virtual void ExecutePixelPickingStaticRenderingEnd() = 0;
		virtual void ExecuteStaticRenderingForObject(Material* aMaterial, std::vector<InstancedRenderEntry>* RenderEntries) = 0;
		void ClearList()
		{
			BeginInstanceRenderEntries.clear();
			EndInstanceRenderEntries.clear();
		}

		std::vector<InstancedRenderEntry> BeginInstanceRenderEntries;
		std::vector<InstancedRenderEntry> EndInstanceRenderEntries;
	};
}