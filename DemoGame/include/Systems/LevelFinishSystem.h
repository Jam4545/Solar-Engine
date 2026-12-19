#pragma once

#include "Solar.h"

class LevelFinishSystem : public Solar::BaseSystem {
public:
	void HandleInput(entt::registry& reg, Solar::TimeManager& time);
	void Update(entt::registry& reg, Solar::TimeManager& time);
	void ImGuiRender(entt::registry& reg, Solar::TimeManager& time);

private:
};