#pragma once

#include "Systems/System.h"

#include <box2d/box2d.h>

namespace Solar {
	class PhysicsSystem : public BaseSystem {
	public:
		PhysicsSystem(b2WorldId& _worldId) : worldId(_worldId) {};
		void Update(entt::registry& reg, TimeManager& time);
	private:
		b2WorldId& worldId;
		float fixedTimeStep = 1.f / 60.f;
		int subStepCount = 4;
		float timeSinceLastStep = 0;
	};
}