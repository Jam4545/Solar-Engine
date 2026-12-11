#pragma once
#include <entt/entt.hpp>
#include <memory>
#include "System.h"
#include "Renderer.h"

namespace Solar {
	class RenderSystem : public Solar::BaseSystem {
	public:
		void Update(entt::registry& reg);
	};
}