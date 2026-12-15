#pragma once
#include "Solar.h"

class DemoScene : public Solar::Scene {
public:
	void Begin(Solar::Engine& engine);
	void HandleInput(Solar::Engine& engine, Solar::TimeManager& time);
	void Update(Solar::Engine& engine, Solar::TimeManager& time);
	void Render(Solar::Engine& engine, Solar::TimeManager& time);
	void ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time);
private:
	std::vector<entt::entity> testObjects;
	entt::entity testObj;
	entt::entity childTestObj;
	entt::entity floorObj;
};