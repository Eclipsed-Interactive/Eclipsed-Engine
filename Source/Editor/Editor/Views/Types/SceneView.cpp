#ifdef ECL_EDITOR
#include "SceneView.h"
#include "HierarchyView.h"

#include "ImGui/imgui.h"

#include "Renderer/RenderCommands/CommandList.h"

#include "Input/Input.h"


#include "EclipsedEngine/Components/Rendering/SpriteRenderer2D.h"

#include "EclipsedEngine/Components/Transform2D.h"

#include "EclipsedEngine/Components/UI/RectTransform.h"

#include "Editor/SelectionContext.h"
#include "Editor/Common/EditorActions.h"

#include "Core/Math/CommonMath.h"

#include "EclipsedEngine/Components/UI/Canvas.h"
#include "EclipsedEngine/Components/Rendering/Camera.h"

#include "Core/Clipboard.h"

#include "EclipsedEngine/ECS/ObjectManager.h"

#include <filesystem>
#include "Core/GraphicsBuffers/CameraBuffer.h"

#include "Core/GraphicsBuffers/EditorBuffer.h"
#include "Renderer/RendererManager.h"
#include "Renderer/IRenderer.h"
#include "Renderer/IGraphicsBuffer.h"
#include "Renderer/IInstancedRenderer.h"

#include "Core/PathManager.h"

#include <ImGui/imgui_internal.h>

#include <fstream>

void Eclipse::Editor::SceneView::TryZoomToObject()
{
	GameObjectID currentGO = SelectionContext::GetCurrentData<GameObjectTarget>();

	if (currentGO.IsEmpty()) return;

	if (ImGui::IsAnyItemActive()) return;

	bool FKeyPressed = ImGui::IsKeyPressed(ImGuiKey_F, false);
	if (!FKeyPressed) return;

	Transform2D* transform = ComponentManager::GetComponent<Transform2D>(currentGO);
	if (transform)
	{
		myInspectorPosition = transform->GetPosition();
		myInspectorScale = Math::Vector2f(1, 1);
		totalYScroll = 0;
		return;
	}

	RectTransform* rectTransform = ComponentManager::GetComponent<RectTransform>(currentGO);
	if (rectTransform)
	{
		myInspectorPosition = rectTransform->myCanvas->gameObject->transform->GetPosition();
		myInspectorScale = Math::Vector2f(1, 1);
		totalYScroll = 0;
		return;
	}
}

void Eclipse::Editor::SceneView::ResetCamera()
{
	myInspectorPosition = { 0, 0 };
	myInspectorScale = Math::Vector2f(1, 1);
	totalYScroll = 0;
}

void Eclipse::Editor::SceneView::ScrollManager()
{
	ImGuiIO& io = ImGui::GetIO();
	float deltaYScroll = io.MouseWheel;

	if (deltaYScroll == 0.0f)
		return;

	float baseFactor = 1.07f;

	float scaleMagnitude = std::log2(myInspectorScale.x + 1.0f);
	float dynamicFactor = baseFactor - (0.02f * scaleMagnitude);

	dynamicFactor = Math::Max(1.001f, dynamicFactor);
	float zoomFactor = (deltaYScroll > 0) ? dynamicFactor : 1.0f / dynamicFactor;

	Math::Vector2f zoomCenter = normalizedMousePosition + myInspectorPosition;

	myInspectorPosition = zoomCenter + (myInspectorPosition - zoomCenter) * (1.0f / zoomFactor);

	myInspectorScale *= {zoomFactor, zoomFactor};
}

void Eclipse::Editor::SceneView::MouseManager()
{
	Math::Vector2i MousePosition = GetSceneViewMousePosition();
	MousePosition.y = myWindowSize.y - MousePosition.y;

	normalizedMousePosition.x = MousePosition.x / myWindowSize.x;
	normalizedMousePosition.y = MousePosition.y / myWindowSize.y;

	normalizedMousePosition.x = normalizedMousePosition.x * 2.f - 1;
	normalizedMousePosition.y = normalizedMousePosition.y * 2.f - 1;

	if (ImGui::IsWindowHovered())
	{
		if (ImGui::IsMouseDown(1) || ImGui::IsMouseDown(2))
			mouseIsDown = true;

		ScrollManager();
	}

	if (!(ImGui::IsMouseDown(1) || ImGui::IsMouseDown(2)))
		mouseIsDown = false;

	if (mouseIsDown)
	{
		ImGuiIO& io = ImGui::GetIO();
		ImVec2 mouseDelta = io.MouseDelta;
		float ResolutionRatio = myWindowSize.x / myWindowSize.y;
		Math::Vector2f Dividend = myWindowSize * 0.5f;
		Math::Vector2f mouseDragdelta = { mouseDelta.x, mouseDelta.y };
		myInspectorPosition -= Math::Vector2f(mouseDragdelta.x / Dividend.y, -mouseDragdelta.y / (Dividend.x / ResolutionRatio)) * (1.f / myInspectorScale);

		//GraphicsEngine::Get()->SetCursor(GraphicsEngine::MouseCursor::Grab);
	}

	if (!ImGui::IsMouseDown(1))
		SpriteDragging();
}

void Eclipse::Editor::SceneView::SpriteDragging()
{
	if (!draggingSprite) return;

	ImGuiIO& io = ImGui::GetIO();
	ImVec2 mouseDelta = io.MouseDelta;
	float ResolutionRatio = myWindowSize.x / myWindowSize.y;
	Math::Vector2f Dividend = myWindowSize * 0.5f;
	Math::Vector2f mouseDragdelta = { mouseDelta.x, mouseDelta.y };
	Math::Vector2f mouseDeltaECL = Math::Vector2f(mouseDragdelta.x / Dividend.y, -mouseDragdelta.y / (Dividend.x / ResolutionRatio)) * (1.f / myInspectorScale);

	GameObjectID currentGO = SelectionContext::GetCurrentData<GameObjectTarget>();
	GameObject* go = ComponentManager::GetGameObject(currentGO);

	if (!go)
		return;

	Transform2D* transform = go->transform;

	Math::Vector2f RotatedExtents = mouseDeltaECL;
	if (go->GetParent())
	{
		float Radians = go->GetParent()->transform->GetRotation();
		Math::Vector3f Position(mouseDeltaECL.x, mouseDeltaECL.y, 1);
		Position = Position * Math::Matrix3x3f::CreateRotation(Radians);

		RotatedExtents = Math::Vector2f(Position.x, Position.y);
	}

	mySpriteMoveVector += RotatedExtents;

	Math::Vector2f positionSnappPosition = mySpriteMoveVector;
	if (myIsSnapping)
	{
		float roundX = std::round(mySpriteMoveVector.x / mySnappingDistance) * mySnappingDistance;
		float roundY = std::round(mySpriteMoveVector.y / mySnappingDistance) * mySnappingDistance;
		positionSnappPosition = { roundX, roundY };
	}

	if (transform)
	{
		transform->SetPosition(mySpriteMouseDownPosition + positionSnappPosition);
		transform->DirtyUpdate();
	}

	RectTransform* rectTransform = ComponentManager::GetComponent<RectTransform>(currentGO);
	if (rectTransform)
	{
		Math::Vector2f translatedPosition = Math::Vector2f(rectTransform->myCanvas->ReferenceResolution.y, rectTransform->myCanvas->ReferenceResolution.y);
		rectTransform->SetPosition(mySpriteMouseDownPosition + positionSnappPosition * translatedPosition * 0.5f);
	}

	if (ImGui::IsMouseReleased(0))
		draggingSprite = false;
}

Eclipse::Math::Vector2ui Eclipse::Editor::SceneView::GetSceneViewMousePosition()
{
	ImVec2 mouse = ImGui::GetMousePos();

	ImVec2 contentMin = ImGui::GetWindowContentRegionMin();
	ImVec2 contentMax = ImGui::GetWindowContentRegionMax();
	ImVec2 contentSize = ImGui::GetContentRegionAvail();
	ImVec2 windowPos = ImGui::GetWindowPos();

	ImVec2 contentScreenMin;
	ImVec2 contentScreenMax;

	contentScreenMin.x = windowPos.x + contentMin.x;
	contentScreenMin.y = windowPos.y + contentMin.y;

	contentScreenMax.x = windowPos.x + contentMax.x;
	contentScreenMax.y = windowPos.y + contentMax.y;

	if (mouse.x >= contentScreenMin.x &&
		mouse.x <= contentScreenMax.x &&
		mouse.y >= contentScreenMin.y &&
		mouse.y <= contentScreenMax.y)
	{
		return Math::Vector2ui(
			static_cast<unsigned int>(mouse.x - contentScreenMin.x),
			static_cast<unsigned int>(mouse.y - contentScreenMin.y)
		);
	}

	return {};
}



void Eclipse::Editor::SceneView::SpriteSelector()
{
	if (!ImGui::IsMouseClicked(0) || !ImGui::IsWindowHovered())
		return;


	Graphics::IRenderer& Renderer = Graphics::RendererManager::GetRenderer();
	
	Graphics::IGraphicsDevice* device = Renderer.GetDevice();
	device->BindFrameBuffer(PixelPickingSceneBuffer.frameBufferIndex);
	device->ClearIntegerFrameBuffer();

	EditorBuffer* editorBuffer;
	Graphics::IGraphicsBuffer* buffer = Renderer.GetGraphicsBuffer();
	buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);
	buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, 35);

	editorBuffer->PixelPicking = 1;
	editorBuffer->IsSceneView = 1;

	Renderer.GetInstancedRendering()->ExecutePixelPickingStaticRenderingBegin();

	Graphics::CommandListManager* commandListManager = Renderer.GetCommandListManager();
	commandListManager->GetSpriteCommandList().Execute();
	commandListManager->GetUICommandList().Execute();
	
	Renderer.GetInstancedRendering()->ExecutePixelPickingStaticRenderingEnd();


	Math::Vector2i MousePosition = GetSceneViewMousePosition();
	MousePosition.y = myWindowSize.y - MousePosition.y;

	int Color = -1;
	device->ReadPixelOnFrameBuffer(MousePosition, &Color);
	// The pick buffer holds the gameobject's small editor pick id, map it back to the gameobject GUID.
	const unsigned pickedPickID = Color;

	GameObjectID pickedID{};
	if (pickedPickID)
	{
		for (const auto& [id, gameobject] : ComponentManager::GetGameObjects())
		{
			if (gameobject && gameobject->GetPickID() == pickedPickID)
			{
				pickedID = id;
				break;
			}
		}
	}

	GameObjectID currentGO = SelectionContext::GetCurrentData<GameObjectTarget>();
	if (currentGO == pickedID && !currentGO.IsEmpty())
	{
		if (ImGui::IsKeyDown(ImGuiKey_LeftAlt) || ImGui::IsKeyDown(ImGuiKey_RightAlt))
		{
			EditorActions::CopyObject(currentGO, true);

			char* data = (char*)ClipBoard::GetClipboardData();
			GameObject* gameobject = InternalSpawnObjectClass::CreateObjectFromJsonString(data);
			SelectionContext::SetActiveContext(GameObjectTarget{ gameobject->GetID() });


			GameObject* pickedGameobject = ComponentManager::GetGameObject(pickedID);


			gameobject->SetParent(nullptr);
		}

		Transform2D* transform = ComponentManager::GetComponent<Transform2D>(SelectionContext::GetCurrentData<GameObjectTarget>());
		if (transform)
		{
			draggingSprite = true;

			mySpriteMouseDownPosition = transform->GetLocalPosition();
			mySpriteMoveVector = { 0, 0 };
		}

		RectTransform* rectTransform = ComponentManager::GetComponent<RectTransform>(SelectionContext::GetCurrentData<GameObjectTarget>());
		if (rectTransform)
		{
			draggingSprite = true;

			mySpriteMouseDownPosition = rectTransform->GetLocalPosition();
			mySpriteMoveVector = { 0, 0 };
		}

		//GameObject* gm = transform->gameObject->GetTopParent();

		//pickedID = gm->GetID();
		//SelectionContext::SetActiveContext(GameObjectTarget{ pickedID });
		//HierarchyView::CurrentGameObjectID = pickedID;

		//if (pickedID)
		//	HierarchyView::OpenParents(pickedID);
	}
	else
	{
		SelectionContext::SetActiveContext(GameObjectTarget{ pickedID });
		HierarchyView::CurrentGameObjectID = pickedID;

		if (!pickedID.IsEmpty())
			HierarchyView::OpenParents(pickedID);
	}
}


void Eclipse::Editor::SceneView::ObjectSnappingGizmo()
{
	ImGui::Checkbox("Snap##MoreSnappingIDS", &myIsSnapping);

	if (myIsSnapping)
	{
		ImGui::Dummy({ 30, 0 });
		ImGui::SetNextItemWidth(75);
		ImGui::DragFloat("SnappDistance##SnappingDistance", &mySnappingDistance, 0.01f);
	}

	ImGui::SetCursorPosX(0);
}

void Eclipse::Editor::SceneView::CheckNChangeSceneImageDimension()
{
	Eclipse::Graphics::IGraphicsDevice* device = Graphics::RendererManager::GetRenderer().GetDevice();
	if (myWindowSize.x != myLastWindowResolution.x || myWindowSize.y != myLastWindowResolution.y)
	{
		device->BindTexture(SceneBuffer.textureIndex);
		device->ChangeImageDimensions(myWindowSize, Graphics::Eclipsed_FrameBufferColorType_RGB, Graphics::Eclipsed_FrameBufferColor_RGB, Graphics::Eclipsed_FrameBufferType_UNSIGNED_BYTE);
		device->BindTexture(0);

		device->BindTexture(PixelPickingSceneBuffer.textureIndex);
		device->ChangeImageDimensions(myWindowSize, Graphics::Eclipsed_FrameBufferColorType_R32I, Graphics::Eclipsed_FrameBufferColor_RED_INTEGER, Graphics::Eclipsed_FrameBufferType_INT);
		device->BindTexture(0);
	}

	myLastWindowResolution = { myWindowSize.x, myWindowSize.y };
}

void Eclipse::Editor::SceneView::CheckDragNDrop()
{
	if (ImGui::BeginDragDropTarget())
	{
		if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_PREFAB"))
		{
			char* charString = reinterpret_cast<char*>(malloc(payload->DataSize + 1));
			memcpy(charString, payload->Data, payload->DataSize);
			memset(charString + payload->DataSize, '\0', 1);

			std::filesystem::path path = PathManager::GetAssetsPath() / charString;

			free(charString);

			std::ifstream stream(path);
			if (!stream.is_open())
			{
				return;
			}

			size_t prefSize = std::filesystem::file_size(path);

			char* data = reinterpret_cast<char*>(malloc(prefSize + 1));
			stream.read(data, prefSize);
			memset(data + prefSize, '\0', 1);
			stream.close();


			ImGuiIO& io = ImGui::GetIO();
			Math::Vector2i MousePosition = GetSceneViewMousePosition();
			MousePosition.y = myWindowSize.y - MousePosition.y - 1.f;
			float ResolutionRatio = myWindowSize.x / myWindowSize.y;
			Math::Vector2f Dividend = myWindowSize * 0.5f;
			Math::Vector2f InWorldMousePosition = Math::Vector2f((float)MousePosition.x / Dividend.y, -(float)MousePosition.y / (Dividend.x / ResolutionRatio)) * (1.f / myInspectorScale);

			Eclipse::GameObject* go = InternalSpawnObjectClass::CreateObjectFromJsonString(data);
			go->transform->SetPosition(myInspectorPosition + InWorldMousePosition);

			free(data);
		}
		if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("DND_SCENE"))
		{
			// Scene loading
		}
		ImGui::EndDragDropTarget();
	}
}

void Eclipse::Editor::SceneView::TryDrawSpriteEdges()
{
	if (!SelectionContext::GetCurrentData<GameObjectTarget>().IsEmpty())
	{
		mySelectedObject = GetComp(::Eclipse::SpriteRenderer2D, SelectionContext::GetCurrentData<GameObjectTarget>());

		if (mySelectedObject && mySelectedObject->GetMaterial().IsReady())
		{
			::Eclipse::Transform2D* transform = GetComp(::Eclipse::Transform2D, SelectionContext::GetCurrentData<GameObjectTarget>());

			//DebugDrawer::Get().Begin();
			//Math::Vector2f textureScale = mySelectedObject->GetMaterial().GetTexture().GetSizeNormalized();
			Math::Vector2f size = mySelectedObject->spriteRectMax - mySelectedObject->spriteRectMin;
			float aspectScale = size.y / size.x;

			//DebugDrawer::DrawSquare(transform->GetPosition() * 0.5f + Math::Vector2f(0.5f, 0.5f), transform->GetRotation(), transform->GetScale() * 0.005f * 0.5f * textureScale * Math::Vector2f(1.f, aspectScale), Math::Color(1.f, 0.4f, 0.7f, 1.f));

			//GizmoManager(transform);

			//DebugDrawer::Get().Render();
		}
	}
}

void Eclipse::Editor::SceneView::RenderSceneView()
{
	Eclipse::Graphics::IGraphicsDevice* device = Graphics::RendererManager::GetRenderer().GetDevice();

	device->BindFrameBuffer(SceneBuffer.frameBufferIndex);
	device->Clear(Graphics::ClearFlags::Color, ClearColor);

	Graphics::IInstancedRenderer* InstancedRenderer = Graphics::RendererManager::GetRenderer().GetInstancedRendering();
	InstancedRenderer->ExecuteStaticRenderingBegin();

	Graphics::CommandListManager* commandListManager = Graphics::RendererManager::GetRenderer().GetCommandListManager();
	commandListManager->GetSpriteCommandList().Execute();
	commandListManager->GetUICommandList().Execute();

	InstancedRenderer->ExecuteStaticRenderingEnd();

	commandListManager->GetDebugDrawCommandList().Execute();
}

void Eclipse::Editor::SceneView::Draw()
{
	ImVec2 windowSize = ImGui::GetContentRegionAvail();
	myWindowSize = { windowSize.x, windowSize.y };

	if (ImGui::BeginMenuBar())
	{
		ObjectSnappingGizmo();
		DrawGizmoButtons(DrawGizmo);
		ImGui::EndMenuBar();
	}

	MouseManager();

	TryZoomToObject();

	TryDrawSpriteEdges();


	auto* device = Graphics::RendererManager::GetRenderer().GetDevice();
	device->SetViewport(myWindowSize);


	auto* buffer = Graphics::RendererManager::GetRenderer().GetGraphicsBuffer();

	CameraBuffer* cameraBuffer = nullptr;
	buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_CameraBuffer, cameraBuffer);

	Math::Vector2f lastInspectorPosition = cameraBuffer->cameraPosition;
	float lastInspectorRotation = cameraBuffer->cameraRotation;
	Math::Vector2f lastInspectorScale = cameraBuffer->cameraScale;

	float aspectRatio = myWindowSize.y / myWindowSize.x;
	cameraBuffer->resolutionRatio = aspectRatio;

	cameraBuffer->cameraPosition = myInspectorPosition;
	cameraBuffer->cameraRotation = myInspectorRotation;
	cameraBuffer->cameraScale = myInspectorScale;

	buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_CameraBuffer, 0);


	CanvasBuffer* canvasBuffer;
	buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_CanvasBuffer, canvasBuffer);
	canvasBuffer->canvasPositionOffset = Math::Vector2f(0, 0);


	// This is not using its own framebuffer but if left click then render and get mouse position color
	SpriteSelector();

	EditorBuffer* editorBuffer;
	buffer->GetBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, editorBuffer);
	editorBuffer->PixelPicking = 0;
	editorBuffer->IsSceneView = 1;

	buffer->SetOrCreateBuffer(Graphics::GraphicsBufferEnum::g_EditorBuffer, 35);
	RenderSceneView();

	editorBuffer->IsSceneView = 0;

	cameraBuffer->cameraPosition = lastInspectorPosition;
	cameraBuffer->cameraRotation = lastInspectorRotation;
	cameraBuffer->cameraScale = lastInspectorScale;


	CheckNChangeSceneImageDimension();
	ImGui::Image(SceneBuffer.textureIndex, ImVec2(myWindowSize.x, myWindowSize.y), ImVec2(0, 1), ImVec2(1, 0));

	CheckDragNDrop();

	device->BindFrameBuffer(0);
}

void Eclipse::Editor::SceneView::InitSceneBuffer()
{
	Graphics::IGraphicsDevice* device = Graphics::RendererManager::GetRenderer().GetDevice();
	
	SceneBuffer = device->CreateFrameBuffer(Eclipse::Graphics::Eclipsed_FrameBufferFiltering_BILINEAR, Eclipse::Graphics::Eclipsed_FrameBufferColorType_RGB, Eclipse::Graphics::Eclipsed_FrameBufferColor_RGB, Eclipse::Graphics::Eclipsed_FrameBufferType_UNSIGNED_BYTE);
	PixelPickingSceneBuffer = device->CreateFrameBuffer(Eclipse::Graphics::Eclipsed_FrameBufferFiltering_POINT, Eclipse::Graphics::Eclipsed_FrameBufferColorType_R32I, Eclipse::Graphics::Eclipsed_FrameBufferColor_RED_INTEGER, Eclipse::Graphics::Eclipsed_FrameBufferType_INT);
}

void Eclipse::Editor::SceneView::InitSelectedObjectShader()
{
	// unsigned vertexShaderID = 0;
	// unsigned pixelShaderID = 0;

	//ResourcePointer<VertexShader> myVertexShader = Resources::Get<VertexShader>((PathManager::GetEngineAssetsPath() / "Default/Shaders/SelectedVertexSpriteShader.glsl").generic_string().c_str());
	//ResourcePointer<PixelShader> myPixelShader = Resources::Get<PixelShader>((PathManager::GetEngineAssetsPath() / "Default/Shaders/SelectedPixelSpriteShader.glsl").generic_string().c_str());

	// mySelectedSpriteHighlightProgram = glCreateProgram();
	// glAttachShader(mySelectedSpriteHighlightProgram, myVertexShader->GetVertexShaderID());
	// glAttachShader(mySelectedSpriteHighlightProgram, myPixelShader->GetPixelShaderID());
	// glLinkProgram(mySelectedSpriteHighlightProgram);
}

void Eclipse::Editor::SceneView::OnOpen()
{
	ActiveImGuiFlag = ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

	InitSceneBuffer();
	InitSelectedObjectShader();

	auto device = Graphics::RendererManager::GetRenderer().GetDevice();
	device->BindFrameBuffer(0);
	device->BindTexture(0);
}
#endif
