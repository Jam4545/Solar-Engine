#pragma once
#include "entt/entt.hpp"
#include "TimeManager.h"

namespace Solar {

	class BaseSystem {
	public:
		virtual void HandleInput(entt::registry& reg) {};
		virtual void Update(entt::registry& reg) {};
		virtual void Render(entt::registry& reg) {};
		virtual void ImGuiRender(entt::registry& reg) {};

	};
}