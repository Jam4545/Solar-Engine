#pragma once
#include <entt/entt.hpp>
#include "System.h"

namespace Solar {
	class RenderSystem : public Solar::BaseSystem {
	public:
		void Update(entt::registry& reg);
	};
}