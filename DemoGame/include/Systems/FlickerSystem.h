#pragma once

#include "Solar.h"

class FlickerSystem : public Solar::BaseSystem {
public:
	void Update(entt::registry& reg);
};