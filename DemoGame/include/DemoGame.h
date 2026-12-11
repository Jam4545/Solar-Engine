#pragma once
#include "Engine.h"
#include "BaseApplication.h"

namespace Demo {
	class DemoGame : public Solar::BaseApplication {
	public:
		void Begin(Solar::Engine& engine);

		void HandleInput(Solar::Engine& engine);
		void Update(Solar::Engine& engine);
		void Render(Solar::Engine& engine);
		void ImGuiRender(Solar::Engine& engine);
	};
}