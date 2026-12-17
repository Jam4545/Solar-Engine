#pragma once

#include "Solar.h"

class BallSpawnerSystem : public Solar::BaseSystem {
public:
	BallSpawnerSystem(Solar::ObjectComponentSystem& _ECS, Solar::InputManager& _input, b2WorldId& _worldId) 
		: ECS(_ECS), input(_input), worldId(_worldId) {};
	void HandleInput(entt::registry& reg, Solar::TimeManager& time);
	void CreateHeavyBall(entt::registry& reg);
	void CreateLightBall(entt::registry& reg);
private:
	Solar::InputManager& input;
	Solar::ObjectComponentSystem& ECS;
	b2WorldId& worldId;
};