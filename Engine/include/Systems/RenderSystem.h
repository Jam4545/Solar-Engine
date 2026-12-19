#pragma once
#include <entt/entt.hpp>
#include <memory>
#include "System.h"
#include "Renderer.h"
#include "ResourceManager.h"

namespace Solar {
	class RenderSystem : public Solar::BaseSystem {
	public:
		void Render(entt::registry& reg, Solar::TimeManager& time);
	private:
	};
}