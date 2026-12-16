#pragma once
#include "Solar.h"
#include "DemoScene.h"

namespace Demo {
	class DemoGame : public Solar::BaseApplication {
	public:
		void Begin(Solar::Engine& engine);

		void HandleInput(Solar::Engine& engine, Solar::TimeManager& time);
		void Update(Solar::Engine& engine, Solar::TimeManager& time);
		void Render(Solar::Engine& engine, Solar::TimeManager& time);
		void ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time);

		void End(Solar::Engine& engine);
	};
}