#pragma once

#include "Solar.h"

class PlayerInputSystem : public Solar::BaseSystem {
public:
	PlayerInputSystem(Solar::InputManager& _input) : input(_input) {};

	void HandleInput(entt::registry& reg, Solar::TimeManager& time);

private:
	Solar::InputManager& input;
};