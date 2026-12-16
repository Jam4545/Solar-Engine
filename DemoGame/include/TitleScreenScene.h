#pragma once
#include "Solar.h"

class TitleScreenScene : public Solar::Scene {
public:
	void Begin(Solar::Engine& engine);
	void HandleInput(Solar::Engine& engine, Solar::TimeManager& time);
	void Update(Solar::Engine& engine, Solar::TimeManager& time);
	void Render(Solar::Engine& engine, Solar::TimeManager& time);
	void ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time);
	void End(Solar::Engine& engine);

private:
	entt::entity logo;
	entt::entity startButton;

	bool switchScene = false;
};