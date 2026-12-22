#include "SpriteRenderer2D.h"

#include "EclipsedEngine/Components/Transform2D.h"
#include "EclipsedEngine/Components/Rendering/Camera.h"
#include "Core/GraphicsBuffers/EditorBuffer.h"

#include "RenderCommands/RenderSprite2DCommand.h"
#include "Renderer/Sprite.h"
#include "Renderer/IRenderer.h"
#include "Renderer/IDrawer.h"
#include "Renderer/RendererManager.h"
#include "Renderer/RenderCommands/CommandList.h"

#include "Physics/PhysicsEngine.h"

#include <AssetSystem/Assets.h>

#include <Core/MainSingleton.h>

namespace Eclipse
{
	Material SpriteRenderer2D::PixelPickMaterial;
	bool SpriteRenderer2D::RenderingFrozen = false;

	void SpriteRenderer2D::SetSpriteRect(const Math::Vector2f& aMin, const Math::Vector2f& aMax)
	{
		spriteRectMin = aMin * mySprite.GetDimDivOne();
		spriteRectMax = aMax * mySprite.GetDimDivOne();
	}

	void SpriteRenderer2D::OnChangeColor()
	{ 
		myMaterialBuffer.color = myMaterial.Color() * myColor;
	}

	void SpriteRenderer2D::OnChangeMaterial()
	{
		hasMaterial = myMaterial.IsReady();

		myMaterialBuffer.color = myMaterial.Color() * myColor;

		Math::Vector2f NewSpriteRectMax = spriteRectMax;
		Math::Vector2f NewSpriteRectMin = spriteRectMin;

		NewSpriteRectMax.y = 1 - NewSpriteRectMax.y;
		NewSpriteRectMin.y = 1 - NewSpriteRectMin.y;

		Math::Vector2f size = NewSpriteRectMax - NewSpriteRectMin;
		myMaterialBuffer.spriteRect = { NewSpriteRectMin.x, NewSpriteRectMin.y, size.x, size.y };
	}

	void SpriteRenderer2D::OnChangeSprite()
	{
		hasSprite = mySprite.IsReady();
		OnChangeMaterial();
	}

	void SpriteRenderer2D::OnChangeMirror()
	{
		mySpriteBuffer.mirrored = { myMirror.x ? -1.f : 1.f, myMirror.y ? -1.f : 1.f };
	}

	void SpriteRenderer2D::OnChangeZIndex()
	{
		InternalzIndex = zIndex;
	}

	void SpriteRenderer2D::SetSprite(const GUID& aGuid)
	{
		if (!aGuid.IsEmpty())
		{
			hasSprite = false;
			return;
		}

		
		SetSprite(Eclipse::AssetSystem::AssetLoader::Load<Texture>(aGuid));
	}

	void SpriteRenderer2D::SetSprite(const Texture& aSprite)
	{
		mySprite = aSprite;
		
		if (mySprite.IsReady()) OnChangeSprite();
	}


	void SpriteRenderer2D::SetMaterial(const GUID& aGuid)
	{
		if (!aGuid.IsEmpty())
		{
			hasMaterial = false;
			return;
		}

		SetSprite(Eclipse::AssetSystem::AssetLoader::Load<Texture>(aGuid));
	}

	void SpriteRenderer2D::SetMaterial(const Material& aMaterial)
	{
		myMaterial = aMaterial;

		if (myMaterial.IsReady()) OnChangeMaterial();
	}

	void SpriteRenderer2D::SetColor(const Math::Color& aColor)
	{
		myColor = aColor;
		OnChangeColor();
	}

	void SpriteRenderer2D::OnComponentAdded()
	{
		PixelPickMaterial = Assets::GetPixelPickMaterial();

		if (myMaterial.IsReady()) hasMaterial = true;
		if (mySprite.IsReady()) hasSprite = true;

		if (!hasMaterial)
		{
			myMaterial = Assets::GetSpriteMaterial();
			hasMaterial = true;
		}

		renderer = &Graphics::RendererManager::GetRenderer();
		drawer = renderer->GetDrawer();

		Eclipse::Graphics::IGraphicsBuffer* buffer = renderer->GetGraphicsBuffer();
		buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);

		graphicsDevice = Graphics::RendererManager::GetRenderer().GetDevice();

		gameObject->transform->AddFunctionToRunOnDirtyUpdate(this, [&](){ RemakeFrustumBox(); });

		OnChangeColor();
		OnChangeMaterial();
		OnChangeMirror();
		OnChangeSprite();
		OnChangeZIndex();
		RemakeFrustumBox();
	}

	void SpriteRenderer2D::CheckInFrustum()
	{
		if (RenderingFrozen)
			return;

		auto* buffer = Graphics::RendererManager::GetRenderer().GetGraphicsBuffer();
		CameraBuffer* cameraBuffer = nullptr;
		buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_CameraBuffer, cameraBuffer);

		Math::Vector2f ScaleWResolutionRatio = 1.f / cameraBuffer->cameraScale;
		ScaleWResolutionRatio.x *= 1.f / cameraBuffer->resolutionRatio;

		Math::Vector2f Min = cameraBuffer->cameraPosition - ScaleWResolutionRatio;
		Math::Vector2f Max = cameraBuffer->cameraPosition + ScaleWResolutionRatio;

		TransformBuffer& transformBuffer = gameObject->transform->myTransformBuffer;

#ifdef ECL_EDITOR
		EditorBuffer* editorBuffer = nullptr;
		buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);
		if (editorBuffer->IsSceneView)
			IsInFrustumScene = Eclipse::PhysicsEngine::InclusiveCollisionCheck(MinBounds, MaxBounds, Min, Max);
		else
			IsInFrustumGame = Eclipse::PhysicsEngine::InclusiveCollisionCheck(MinBounds, MaxBounds, Min, Max);
#else
		IsInFrustumGame = Eclipse::PhysicsEngine::InclusiveCollisionCheck(MinBounds, MaxBounds, Min, Max);
#endif
	}

	void SpriteRenderer2D::RemakeFrustumBox()
	{
		TransformBuffer& transformBuffer = gameObject->transform->myTransformBuffer;

		Math::Vector2f AbsScale(std::abs(transformBuffer.Scale.x), std::abs(transformBuffer.Scale.y));

		Math::Vector2f HalfExtents = AbsScale * 0.5f * 0.01f;

		float Radians = transformBuffer.Rotation;
		float C = std::abs(std::cos(Radians));
		float S = std::abs(std::sin(Radians));

		Math::Vector2f RotatedExtents;
		RotatedExtents.x = HalfExtents.x * C + HalfExtents.y * S;
		RotatedExtents.y = HalfExtents.x * S + HalfExtents.y * C;

		MinBounds = transformBuffer.Position - RotatedExtents;
		MaxBounds = transformBuffer.Position + RotatedExtents;
	}

	void SpriteRenderer2D::Render()
	{
		if (!gameObject->transform)
			return;

		myMaterialBuffer.color = myMaterial.Color() * myColor;

		Graphics::CommandListManager* commandListManager = Graphics::RendererManager::GetRenderer().GetCommandListManager();

		commandListManager->GetSpriteCommandList().Enqueue([this]() { RemakeFrustumBox(); CheckInFrustum(); });
		

		if (gameObject->GetIsStatic())
		{
			Graphics::IInstancedRenderer* InstancedRenderer = Graphics::RendererManager::GetRenderer().GetInstancedRendering();

			if (mySprite.IsReady())
				SavedTextureFromMaterial = mySprite;
			else
			{
				SavedTextureFromMaterial = GetMaterial().GetTexture();
			}

			//InstancedRenderer->AddRenderObject(&gameObject->transform->myTransformBuffer, &mySpriteBuffer, &myMaterialBuffer, &SavedTextureFromMaterial, gameObject->GetPickID(), &IsInFrustumGame, &IsInFrustumScene, GetZIndex());
		}
		else
		{
			commandListManager->GetSpriteCommandList().Enqueue<RenderSprite2DCommand>(this);
		}
	}

	void SpriteRenderer2D::Draw(unsigned aProgramID)
	{
		if (!hasMaterial || IsDeleted)
			return;


		auto* buffer = Graphics::RendererManager::GetRenderer().GetGraphicsBuffer();
		
#ifdef ECL_EDITOR
		EditorBuffer* editorBuffer = nullptr;
		buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);
		if (editorBuffer->IsSceneView)
		{
			if (!IsInFrustumScene)
				return;
		}
		else
		{
			if (!IsInFrustumGame)
				return;
		}
#else
		if (!IsInFrustumGame)
			return;
#endif

#ifdef ECL_EDITOR
		if (editorBuffer->PixelPicking)
			editorBuffer->PixelPickColor = gameObject->GetPickID();

		buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, 35);

		if (editorBuffer->PixelPicking)
			PixelPickMaterial.Bind();
		else
			myMaterial.Bind();

		if (mySprite.IsReady())
			mySprite.Bind();
#else
		//graphicsDevice->BindMaterial(material);
		myMaterial.Bind();
		if (mySprite.IsReady())
			mySprite.Bind();
#endif

		//Math::Vector2f scaleMultiplier;
		//if (mySprite.IsValid())
		//{
		//	//scaleMultiplier = mySprite.GetTextureSizeNormilized();
		//	graphicsDevice->BindTexture(0, mySprite);
		//}
		//else
		//	scaleMultiplier = myMaterial.GetTexture().GetTextureSizeNormilized();

		buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_TransformBuffer, 1, &gameObject->transform->myTransformBuffer);
		buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_SpriteBuffer, 3, &mySpriteBuffer);
		buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_MaterialBuffer, 5, &myMaterialBuffer);

		drawer->DrawSprite();
	}
}
