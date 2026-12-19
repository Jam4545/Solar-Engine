#pragma once

#include "Solar.h"

class BallSpawnerSystem : public Solar::BaseSystem {
public:
	BallSpawnerSystem(b2WorldId& _worldId) : worldId(_worldId) {};
	void HandleInput(entt::registry& reg, Solar::TimeManager& time);
	void CreateHeavyBall(entt::registry& reg);
	void CreateLightBall(entt::registry& reg);
private:
	b2WorldId& worldId;
};