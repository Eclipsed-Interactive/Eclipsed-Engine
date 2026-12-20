#include "TextRenderer.h"

#include "Renderer/Sprite.h"
#include "Renderer/IRenderer.h"
#include "Renderer/IDrawer.h"
#include "Renderer/RendererManager.h"
#include "Renderer/RenderCommands/CommandList.h"

#include "EclipsedEngine/Components/UI/RectTransform.h"
#include "EclipsedEngine/Components/UI/Canvas.h"

#include "AssetSystem/DefaultAssetsManager.h"
#include "Core/MainSingleton.h"
#include "Core/GraphicsBuffers/TextMaterialBuffer.h"
#include "Core/GraphicsBuffers/TransformBuffer.h"

#include "Core/UtilityMacros.h"

#ifdef ECL_EDITOR
#include <Core/GraphicsBuffers/EditorBuffer.h>
#endif

#include <Core/FontData.h>
#include <AssetSystem/Assets/Data/FontData.hpp>

namespace Eclipse
{
#ifdef ECL_EDITOR
	void TextRenderer::EditorUpdate()
	{
		// TODO: should be called form Comp manager
		
		//OnDrawGizmos();
		
	}
	void TextRenderer::OnChangeFontSize()
	{
	}
#endif

	void TextRenderer::TransformUpdate()
	{
		auto tranform = gameObject->GetComponent<RectTransform>();

		Canvas* canvas = tranform->myCanvas;
		if (!canvas)
		{
			tranform->myIsDirty = false;
			return;
		}

		Canvas::EditorCanvasCameraTransform& canvasCameraTransform = canvas->canvasCameraTransform;
		Math::Vector2f resolution = canvas->ReferenceResolution;
		Math::Vector2f canvasScaleRelationOneDiv = { 1.f / resolution.x, 1.f / resolution.y };

		TextTransformBuffer.Position = tranform->GetPosition();

#ifdef ECL_EDITOR
		Graphics::IRenderer* Renderer = MainSingleton::GetPointer<Graphics::IRenderer>();
		Graphics::IGraphicsBuffer* GraphicsBuffer = Renderer->GetGraphicsBuffer();
		EditorBuffer* editorBuffer;
		GraphicsBuffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);

#endif
		TextTransformBuffer.Position *= canvasCameraTransform.ScaleMultiplier;
		TextTransformBuffer.Position += canvasCameraTransform.PositionOffset;

		TextTransformBuffer.Scale = tranform->WidthHeightPX * canvasScaleRelationOneDiv * ((float)FontSize * 0.005f);

		Math::Vector2f multiplier;


		if (!tranform->ScaleWithCanvasX)
			multiplier.x = canvasCameraTransform.ScaleMultiplier.x;
		else
			multiplier.x = 2;
		if (!tranform->ScaleWithCanvasY)
			multiplier.y = canvasCameraTransform.ScaleMultiplier.y;
		else
			multiplier.y = 2;

		TextTransformBuffer.Scale *= multiplier;


		TextTransformBuffer.Scale.x *= 2.f;

		TextTransformBuffer.Rotation = canvasCameraTransform.Rotation;
	}


	void TextRenderer::OnComponentAdded()
	{
		TextMaterial = Assets::GetTextMaterial();
		TextFont = Assets::GetFont();

		gameObject->GetComponent<RectTransform>()->AddFunctionToRunOnDirtyUpdate([&]() {
			TransformUpdate();
			});
	}

#ifdef ECL_EDITOR
	void TextRenderer::OnDrawGizmos()
	{
		//if (drawRectGizmos)
		//{
		//	auto tranform = gameObject->GetComponent<RectTransform>();
		//	if (!tranform)
		//		return;
		//	if (!tranform->myCanvas)
		//		return;

		//	Math::Vector2f resolution = tranform->myCanvas->ReferenceResolution;
		//	float aspectRatio = resolution.x / resolution.y;
		//	Math::Vector2f canvasScaleRelationOneDiv = { 1.f / resolution.x, 1.f / resolution.y };

		//	const Math::Vector2f& position = tranform->GetPosition() * canvasScaleRelationOneDiv * Math::Vector2f(aspectRatio, 1);
		//	//float rotation = gameObject->transform->GetRotation();
		//	Math::Vector2f scale = tranform->WidthHeightPX.Get() * myRect * canvasScaleRelationOneDiv;
		//	scale.x *= aspectRatio;


		//	//Math::Vector2f CanvasPosition = canvasScaleRelationOneDiv * tranform->myCanvas->canvasCameraTransform.PositionOffset * 0.5f;

		//	DebugDrawer::DrawSquareMinMax(position - scale, position + scale, Math::Color(0.7f, 0.7f, 0.7f, 1.f));
		//}
	}
#endif

	void TextRenderer::Render()
	{
		Graphics::CommandListManager* commandListManager = Eclipse::Graphics::RendererManager::GetRenderer().GetCommandListManager();

		Eclipse::Graphics::CommandList* ActiveCommandlist = &commandListManager->GetSpriteCommandList();

		auto transform = gameObject->GetComponent<RectTransform>();
		if (transform->myCanvas && transform->myCanvas->WorldSpace)
			ActiveCommandlist = &commandListManager->GetSpriteCommandList();

		ActiveCommandlist->Enqueue([&]() {
			this->Draw();
			});
	}

	void TextRenderer::Draw()
	{
		if (!TextMaterial.IsReady())
			return;
		if (!TextFont.IsReady())
			return;

		auto transform = gameObject->GetComponent<RectTransform>();

		if (!transform)
			return;
		if (!transform->myCanvas)
			return;

		Graphics::IRenderer* Renderer = MainSingleton::GetPointer<Graphics::IRenderer>();
		Graphics::IGraphicsBuffer* GraphicsBuffer = Renderer->GetGraphicsBuffer();
		Graphics::IGraphicsDevice* Device = Renderer->GetDevice();

		transform->myCanvas->SetCanvasTransformProperties();

		TextMaterial.Bind();


		InternalFont& CurrentFont = TextFont.GetData()->myFontData;

		TransformUpdate();

		Math::Vector2f resolution = transform->myCanvas->ReferenceResolution;
		Math::Vector2f scaleRect = TextTransformBuffer.Scale * TextRect * resolution;
		scaleRect.x *= 0.5f;

		lineOffsets.resize(1);
		lineOffsets.back() = 0;

		const char* textInConstChar = Text.c_str();
		for (int i = 0; i < Text.size(); i++)
		{
			char character = textInConstChar[i];
			if (character == '\n')
			{
				lineOffsets.emplace_back(0.f);
				continue;
			}

			const Eclipse::Character& characterFace = CurrentFont.GetCharTexture(character);
			float convertedAdvance = (float)(characterFace.advance) * 100.f * TextTransformBuffer.Scale.x;
			lineOffsets.back() += convertedAdvance * 0.5f * TextAlignment * CharacterSpacing;
		}


		Math::Vector2f textOffset = { 0, 0 };
		if (TextAlignment == 0 || TextAlignment == 3)
			textOffset.x -= scaleRect.x;
		else if (TextAlignment == 2)
			textOffset.x += scaleRect.x - TextTransformBuffer.Scale.x;

		Math::Vector2f startOffset = textOffset;
		if (TextCentering == 0)
			;//textOffset.y = (scaleRect.y - myFontSize * 4.f);
		else if (TextCentering == 1)
			;//textOffset.y = myFontSize * -3.f * lineOffsets.size();
		else if (TextCentering == 2)
			;//textOffset.y = (-scaleRect.y + 0.0125f)  * lineOffsets.size();



		float LastCharacterAdvance = 0;
		int currentLineCount = 0;
		for (int i = 0; i < Text.size(); i++)
		{
			char character = textInConstChar[i];

			if (character == '\n')
			{
				textOffset.y -= TextTransformBuffer.Scale.y * 1200.f * EnterSpacing * FontSize;
				textOffset.x = startOffset.x;
				LastCharacterAdvance = 0.f;

				currentLineCount++;

				continue;
			}
			else if (character == ' ')
			{
				// This is awfully high but does make it look right so if find a more reaonable nuymber then use that
				textOffset.x += 5000.f * SpaceSpacing * TextTransformBuffer.Scale.x;

				continue;
			}

			if (!CurrentFont.CharacterExists(character))
				character = '\n';

			const Character& characterFace = CurrentFont.GetCharTexture(character);
			float characterAdvance = LastCharacterAdvance * TextTransformBuffer.Scale.x;

			Device->BindTexture(0, characterFace.textureID);

			TextTextBuffer.size = { (float)characterFace.size.x, (float)characterFace.size.y };

			float lineOffset = 0;
			if (TextAlignment != 0)
				lineOffset = lineOffsets[currentLineCount] - TextTransformBuffer.Scale.x * CharacterSpacing;

			textOffset.x += characterAdvance * CharacterSpacing * 1.5f;

			LastCharacterAdvance = (float)(characterFace.advance);


			const float pxX = 100.f * TextTransformBuffer.Scale.x;
			const float pxY = 100.f * TextTransformBuffer.Scale.y;

			TextTextBuffer.offset.x = textOffset.x + (characterFace.bearing.x + characterFace.size.x * 0.5f) * pxX;
			TextTextBuffer.offset.y = textOffset.y + (characterFace.bearing.y - characterFace.size.y * 0.5f) * pxY;

			CanvasBuffer* canvasBuffer;
			GraphicsBuffer->GetBuffer(Graphics::GraphicsBufferEnum::g_CanvasBuffer, canvasBuffer);


#ifdef ECL_EDITOR
			EditorBuffer* editorBuffer;
			GraphicsBuffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);
			editorBuffer->PixelPickColor = gameObject->GetPickID();
			GraphicsBuffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, 35);

			if (editorBuffer->PixelPicking)
			{
				myMaterialBuffer.color = {gameObject->myPixelPickColor.x, gameObject->myPixelPickColor.y, gameObject->myPixelPickColor.z, gameObject->myPixelPickColor.w};
			}
			else
			{
				myMaterialBuffer.color = TextColor;
			}

			if (!editorBuffer->IsSceneView)
			{
				if (!transform->myCanvas->WorldSpace)
					canvasBuffer->canvasPositionOffset = transform->myCanvas->canvasCameraTransform.PositionOffset;
				else
					canvasBuffer->canvasPositionOffset = { 0, 0 };
			}
#else
			if (!transform->myCanvas->WorldSpace)
				canvasBuffer->canvasPositionOffset = transform->myCanvas->canvasCameraTransform.PositionOffset;
			else
				canvasBuffer->canvasPositionOffset = { 0, 0 };

#endif
			GraphicsBuffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_TransformBuffer, 1, &TextTransformBuffer);
			GraphicsBuffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_CanvasBuffer, 2, canvasBuffer);
			GraphicsBuffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_TextBuffer, 3, &TextTextBuffer);
			GraphicsBuffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_MaterialBuffer, 5, &myMaterialBuffer);

			Graphics::IRenderer& renderer = MainSingleton::GetInstance<Graphics::IRenderer>();
			Graphics::IDrawer* drawer = renderer.GetDrawer();
			drawer->DrawSprite();
		}

		int test = 89354;
	}

	void TextRenderer::SetFontSize(float aFontSize)
	{
		FontSize = aFontSize;
	}

	void TextRenderer::SetFont(const char* aFont)
	{

	}

	void TextRenderer::SetText(const char* aText)
	{
		Text = aText;
	}
}
