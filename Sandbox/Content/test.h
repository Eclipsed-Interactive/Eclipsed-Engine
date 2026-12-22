#pragma once

#include <EclipsedEngine/Components/Component.h>

namespace Eclipse
{
    class Test : public Component
    {
		  MAKE_REFLECTABLE(Test);
		  REFLECTION_FLAG(COMPONENT);
      
		  COMPONENT_BASE_2(Test, UINT_MAX * 0.5f)
    };
}