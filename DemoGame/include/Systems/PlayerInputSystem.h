#pragma once

#include "Solar.h"

class PlayerInputSystem : public Solar::BaseSystem {
public:
	void HandleInput(entt::registry& reg, Solar::TimeManager& time);

private:
};