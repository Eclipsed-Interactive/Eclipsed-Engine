#pragma once

#include "EclipsedEngine/Components/Component.h"
#include "EclipsedEngine.Core.hpp"

#include "Core/GraphicsBuffers/MaterialBuffer.h"

namespace Eclipse
{
    class BaseRenderComponent : public Component
    {
    public:
        MaterialBuffer myMaterialBuffer;

        //float GetZIndex() override { return ZIndex; }
    };
}
