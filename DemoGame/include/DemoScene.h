#pragma once
#include "Solar.h"

class DemoScene : public Solar::Scene {
public:
	void Init();
	void HandleInput(Solar::Engine& engine, Solar::TimeManager& time);
	void Update(Solar::Engine& engine, Solar::TimeManager& time);
	void Render(Solar::Engine& engine, Solar::TimeManager& time);
	void ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time);
private:
};