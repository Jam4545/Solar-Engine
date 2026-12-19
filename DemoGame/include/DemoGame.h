#pragma once
#include "Solar.h"
#include "DemoScene.h"

namespace Demo {
	class DemoGame : public Solar::BaseApplication {
	public:
		void Begin();

		void HandleInput();
		void Update();
		void Render();
		void ImGuiRender();

		void End();
	};
}