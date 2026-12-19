#pragma once

#include "Solar.h"

class LevelFinishSystem : public Solar::BaseSystem {
public:
	LevelFinishSystem(Solar::InputManager& _input) : input(_input) {};

	void HandleInput(entt::registry& reg, Solar::TimeManager& time);
	void Update(entt::registry& reg, Solar::TimeManager& time);
	void ImGuiRender(entt::registry& reg, Solar::TimeManager& time);

private:
	Solar::InputManager& input;
};