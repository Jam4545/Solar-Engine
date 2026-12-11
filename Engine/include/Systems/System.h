#pragma once
#include "entt/entt.hpp"
#include "TimeManager.h"

namespace Solar {

	class BaseSystem {
	public:
		virtual void HandleInput(entt::registry& reg, Solar::TimeManager& time) {};
		virtual void Update(entt::registry& reg, Solar::TimeManager& time) {};
		virtual void Render(entt::registry& reg, Solar::TimeManager& time) {};
		virtual void ImGuiRender(entt::registry& reg, Solar::TimeManager& time) {};

	};
}