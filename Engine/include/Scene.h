#pragma once
#include <vector>
#include <memory>
#include <entt/entt.hpp>
#include "Systems/System.h"
#include "Engine.h"
#include "TimeManager.h"

namespace Solar {

	class Scene
	{
	public:
		Scene();
		virtual void Begin(Engine& engine);

		virtual void HandleInput(Engine& engine, TimeManager& time);
		virtual void Update(Engine& engine, TimeManager& time);
		virtual void Render(Engine& engine, TimeManager& time);
		virtual void ImGuiRender(Engine& engine, TimeManager& time);

		entt::registry registry;
		std::vector<std::unique_ptr<Solar::BaseSystem>> systems;
	};
}