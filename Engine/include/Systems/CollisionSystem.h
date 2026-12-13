#pragma once
#include <entt/entt.hpp>
#include "Systems/System.h"

namespace Solar {
	class CollisionSystem : public BaseSystem {
	public:
		void Update(entt::registry& reg, Solar::TimeManager& time);
	};
}