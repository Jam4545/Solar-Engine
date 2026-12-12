#pragma once
#include <entt/entt.hpp>
#include <memory>
#include "System.h"

namespace Solar {
	class ParentChildSystem : public Solar::BaseSystem {
	public:
		void Update(entt::registry& reg, Solar::TimeManager& time);
	};
}