#pragma once

#include "Solar.h"

class LevelFinishSystem : public Solar::BaseSystem {
	void Update(entt::registry& reg, Solar::TimeManager& time);
};