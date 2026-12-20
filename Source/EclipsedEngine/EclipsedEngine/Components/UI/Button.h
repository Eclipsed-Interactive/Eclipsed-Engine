#pragma once

#include "EclipsedEngine/Components/Component.h"

#include "Core/EventSystem/EventSystem.h"

#include "Core/Math/Vector/Vector2.h"

#include "EclipsedEngine.Core.hpp"

namespace Eclipse
{
	class ECL_API Button : public Component
	{
		MAKE_REFLECTABLE(Button);
		REFLECTION_FLAG(COMPONENT);

		COMPONENT_BASE_2(Button, 0)

	public:
		void Update() override;
		void Awake() override;

	private:
		bool IsMouseInsideRect();
		void UpdateRectProperties();

		static void Print();

	public:
		Event<> OnClickEvent;

	private:
		Math::Vector2f lowerLeftCorner;
		Math::Vector2f topRightCorner;
	};
}