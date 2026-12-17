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
	entt::entity player;
	entt::entity playerChild;
	entt::entity floorObj1;
	entt::entity floorObj2;
	entt::entity floorObj3;
	entt::entity finishBox;
};