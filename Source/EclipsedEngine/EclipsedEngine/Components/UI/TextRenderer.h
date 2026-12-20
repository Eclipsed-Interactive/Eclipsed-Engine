#pragma once

#include "EclipsedEngine/Components/Rendering/BaseRenderComponent.h"

#include "AssetSystem/Assets/Types/Shader.h"
#include <AssetSystem/Assets/Types/Font.h>
#include "AssetSystem/Assets/Types/Material.h"

#include "Core/PathManager.h"
#include "Core/GraphicsBuffers/TextBuffer.h"
#include "Core/GraphicsBuffers/TextMaterialBuffer.h"
#include "Core/GraphicsBuffers/TransformBuffer.h"


#include "EclipsedEngine.Core.hpp"

namespace Eclipse
{
    class ECL_API TextRenderer : public BaseRenderComponent
    {
        MAKE_REFLECTABLE(TextRenderer);
        REFLECTION_FLAG(COMPONENT);

        COMPONENT_BASE_2(TextRenderer, 20)

    public:
#ifdef ECL_EDITOR
        void EditorUpdate() override;
        void OnChangeFontSize();
#endif
        void OnComponentAdded() override;
        void TransformUpdate();

        void Render() override;
        void Draw();

        void SetFont(const char* aFont);
        void SetFontSize(float aFontSize);

        void SetText(const char* aText);

        //void DrawInspector() override;

        //void DrawMultilineInspector();
        //void DrawAlignmentInspector(const ImColor& onColor, const ImColor& offColor);
        //void DrawCenteringInspector(const ImColor& onColor, const ImColor& offColor);

#ifdef ECL_EDITOR
        void OnDrawGizmos() override;
#endif

        [[SerializeField]]
        Font TextFont;
        
        //[[SerializeField]]
        std::string Text = "Flappy Wuyang\nTesting Enter\nSpacing";

        [[SerializeField]]
        Math::Color TextColor = Math::Color(1, 1, 1, 1);

        [[SerializeField, Step(0.01f), OnChange(OnChangeFontSize)]]
        float FontSize = 48.f;
        [[SerializeField, Step(0.01f)]]
        Math::Vector2f TextRect = Math::Vector2f(1.f, 1.f);

        [[SerializeField, Step(0.01f)]]
        float CharacterSpacing = 1.f;
        [[SerializeField, Step(0.01f)]]
        float EnterSpacing = 1.f;
        [[SerializeField, Step(0.01f)]]
        float SpaceSpacing = 1.f;

        static inline bool drawRectGizmos = true;

    private:
        Material TextMaterial;

        int TextAlignment = 2;
        int TextCentering = 1;

        std::vector<float> lineOffsets;

        TransformBuffer TextTransformBuffer;
        TextBuffer TextTextBuffer;
    };
}
