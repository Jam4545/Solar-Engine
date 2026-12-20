#pragma once
#include "Solar.h"

namespace Demo {
	class DemoApp : public Solar::BaseApplication {
	public:
		void Begin();

		void HandleInput();
		void Update();
		void Render();
		void ImGuiRender();

		void End();
	};
}