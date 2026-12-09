#pragma once
#include "entt/entt.hpp"

namespace Solar {

	class BaseSystem {
	public:
		virtual void Update(entt::registry& reg);
	};
}