#pragma once
#include <entt/entt.hpp>
#include <memory>
#include "System.h"
#include "Renderer.h"

namespace Solar {
	class RenderSystem : public Solar::BaseSystem {
	public:
		RenderSystem(Renderer& _renderer) : renderer(_renderer) {};
		void Render(entt::registry& reg, Solar::TimeManager& time);
	private:
		Renderer& renderer;
	};
}