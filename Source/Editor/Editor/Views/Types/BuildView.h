#pragma once

#include "Editor/Views/IEditorView.h"

namespace Eclipse::Editor
{
	class BuildView : public EditorView<BuildView>
	{
		BASIC_VIEW("Build")

	public:
		void Draw() override;
 	};
}