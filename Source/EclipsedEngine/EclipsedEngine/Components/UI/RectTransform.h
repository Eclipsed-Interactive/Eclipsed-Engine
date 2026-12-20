#pragma once

#include "ECS/ComponentManager.h"
#include "EclipsedEngine/Components/Component.h"
#include "EclipsedEngine.Core.hpp"


namespace Eclipse
{
    class ECL_API RectTransform : public Component
    {
        MAKE_REFLECTABLE(RectTransform);
        REFLECTION_FLAG(COMPONENT);

        COMPONENT_BASE_2(RectTransform, UINT_MAX * 0.5f)

    private:
        void UpdateTransforms();

        void AddParentPosition(GameObject* aParent, Math::Vector2f& aPosition) const;
        
    public:
        void EditorUpdate() override;

        void DirtyUpdate();

        
        Math::Vector2f GetPosition() const;
        Math::Vector2f GetLocalPosition();
        
        void SetPosition(const Math::Vector2f& aPosition);

        void AddFunctionToRunOnDirtyUpdate(const std::function<void()>& aFunction);
        
        //void RectTransform::AddParentScale(GameObject* aParent, Math::Vector2f& aPosition) const;

    public:
        [[SerializeField, Step(1.f)]]
        Math::Vector2f Position = Math::Vector2f(0, 0);

        [[SerializeField, Step(1.f)]]
        Math::Vector2f WidthHeightPX = Math::Vector2f(100, 100);

        
        [[SerializeField]] bool ScaleWithCanvasX = false;
        [[SerializeField]] bool ScaleWithCanvasY = false;

        [[SerializeField]] bool AlignLeft = false;
        [[SerializeField]] bool AlignTop = false;
        [[SerializeField]] bool AlignRight = false;
        [[SerializeField]] bool AlignBottom = false;

        Math::Vector2f GlobalPosition;
        
        Math::Vector2f lastPosition;
        Math::Vector2f lastWidthHeightPX;
        
        class Canvas* myCanvas;

        std::vector<std::function<void()>> myFunctionsToRunOnDirtyUpdate;

        bool myIsDirty = false;
    };
}