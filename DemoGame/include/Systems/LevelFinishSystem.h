#pragma once

#include "Solar.h"

class LevelFinishSystem : public Solar::BaseSystem {
public:
	void HandleInput(entt::registry& reg);
	void Update(entt::registry& reg);
	void ImGuiRender(entt::registry& reg);

private:
};