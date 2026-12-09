#pragma once
#include <entt/entt.hpp>

namespace Solar {
	class RenderSystem : public BaseSystem {
	public:
		void Update(entt::registry& reg);
	};
}