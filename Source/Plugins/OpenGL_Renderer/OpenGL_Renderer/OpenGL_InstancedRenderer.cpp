#include "OpenGL_InstancedRenderer.h"

#include "EclipsedEngine/Components/Rendering/SpriteRenderer2D.h"

#include "Renderer/IRenderer.h"
#include "Renderer/IDrawer.h"
#include "Renderer/RendererManager.h"

#include "AssetSystem/Assets.h"

#include <OpenGL/glad/glad.h>

namespace Eclipse::Graphics::OpenGL
{
	void OpenGL_InstancedRenderer::Init()
	{
		//myInstanceMaterial = Assets::AssetManager::LoadDefault<Assets::Material>(Assets::DefaultAssetType::MATERIAL_2D_INSTANCE_SPRITE);
	}

	void OpenGL_InstancedRenderer::AddRenderObject(TransformBuffer* aTransformBuffer, SpriteBuffer* aSpriteBuffer, MaterialBuffer* aMaterialBuffer, Texture* aSprite, int PixelPickColor, bool* IsInFrustumGame, bool* IsInFrustumScene, int aZLayer)
	{
		GUID AssetID = { 0 };

		if (aSprite->IsReady())
			AssetID = aSprite->GetGUID();

		std::vector<InstancedRenderEntry>* PtrToObjectList;

		if (aZLayer > 0)
			PtrToObjectList = &EndInstanceRenderEntries;
		else
			PtrToObjectList = &BeginInstanceRenderEntries;

		InstancedRenderEntry* RenderEntry = nullptr;
		for (auto& RenderObject : *PtrToObjectList)
		{
			if (RenderObject.ZLayer != aZLayer)
				continue;
			if (RenderObject.Sprite->GetGUID() != aSprite->GetGUID())
				continue;
			if (RenderObject.MaterialBuffer->color != aMaterialBuffer->color)
				continue;

			RenderEntry = &RenderObject;
		}

		if (!RenderEntry)
		{
			InstancedRenderEntry& InstanceRenderEntry = PtrToObjectList->emplace_back();
			RenderEntry = &InstanceRenderEntry;
		}

		InstancedRenderObject& object = RenderEntry->RenderObjects.emplace_back();
		object.SpriteBuffer = aSpriteBuffer;
		object.IsInFrustumGame = IsInFrustumGame;
		object.IsInFrustumScene = IsInFrustumScene;

		RenderEntry->MaterialBuffer = aMaterialBuffer;
		RenderEntry->Sprite = aSprite;
		RenderEntry->ZLayer = aZLayer;

#ifdef ECL_EDITOR
		memcpy(&object.InstanceTransform, aTransformBuffer, sizeof(Math::Vector2f) * 2 + sizeof(float));
		object.InstanceTransform.PixelPickColor = PixelPickColor;
#endif
	}

	void OpenGL_InstancedRenderer::ExecuteStaticRenderingBegin()
	{
		static Material myInstanceMaterial = Assets::GetInstancedSpriteMaterial();

		ExecuteStaticRenderingForObject(&myInstanceMaterial, &BeginInstanceRenderEntries);
	}

	void OpenGL_InstancedRenderer::ExecuteStaticRenderingEnd()
	{
		static Material myInstanceMaterial = Assets::GetInstancedSpriteMaterial();

		ExecuteStaticRenderingForObject(&myInstanceMaterial, &EndInstanceRenderEntries);
	}

	void OpenGL_InstancedRenderer::ExecutePixelPickingStaticRenderingBegin()
	{
		static Material PixelPickMaterial = Assets::GetInstancedPixelPickMaterial();

		ExecuteStaticRenderingForObject(&PixelPickMaterial, &BeginInstanceRenderEntries);
	}

	void OpenGL_InstancedRenderer::ExecutePixelPickingStaticRenderingEnd()
	{
		static Material PixelPickMaterial = Assets::GetInstancedPixelPickMaterial();

		ExecuteStaticRenderingForObject(&PixelPickMaterial, &EndInstanceRenderEntries);
	}

	void OpenGL_InstancedRenderer::ExecuteStaticRenderingForObject(Material* aMaterial, std::vector<InstancedRenderEntry>* RenderEntries)
	{
		auto* buffer = Graphics::RendererManager::GetRenderer().GetGraphicsBuffer();
		auto* graphicsDevice = Graphics::RendererManager::GetRenderer().GetDevice();

		for (auto& RenderVector : *RenderEntries)
		{
			aMaterial->Bind();
			if (RenderVector.Sprite->IsReady())
				RenderVector.Sprite->Bind();

			//SpriteBuffer GraphicsSpriteBuffer;
			//GraphicsSpriteBuffer.mirrored = { 1, 1 };
			//GraphicsSpriteBuffer.spriteScaleMultiplier = { 0, 0 };
			//buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_SpriteBuffer, 3, RenderVector.SpriteBuffer);

			buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_MaterialBuffer, 5, RenderVector.MaterialBuffer);

			std::vector<Sprite::InstanceTransform> instanceTransform;
			for (auto& RenderComponent : RenderVector.RenderObjects)
			{
#ifdef ECL_EDITOR
				auto* buffer = Graphics::RendererManager::GetRenderer().GetGraphicsBuffer();
				EditorBuffer* editorBuffer = nullptr;
				buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);
				if (editorBuffer->IsSceneView)
				{
					if (!(*RenderComponent.IsInFrustumScene))
						continue;
				}
				else
				{
					if (!(*RenderComponent.IsInFrustumGame))
						continue;
				}
#else
				if (!(*RenderComponent.IsInFrustumGame))
					continue;
#endif

				instanceTransform.emplace_back(RenderComponent.InstanceTransform);
			}

			Graphics::IRenderer& renderer = Graphics::RendererManager::GetRenderer();

			glBindBuffer(GL_ARRAY_BUFFER, renderer.GetDrawer()->mySprite->GetInstanceVBOID());
			glBufferData(GL_ARRAY_BUFFER, instanceTransform.size() * sizeof(Sprite::InstanceTransform), instanceTransform.data(), GL_DYNAMIC_DRAW);

			unsigned VBOID = renderer.GetDrawer()->mySprite->GetSpriteBufferID();
			glBindVertexArray(VBOID);
			glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, instanceTransform.size());
			glBindVertexArray(0);
		}
	}
}