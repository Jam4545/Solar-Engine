#pragma once
#include <vector>
#include <memory>
#include <entt/entt.hpp>
#include "Systems/System.h"
#include "Engine.h"
#include "TimeManager.h"
#include <box2d/box2d.h>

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

		virtual void End(Engine& engine);

		entt::registry registry;

		// Vector of systems, should already contain: RenderSystem, ParentChildSystem
		std::vector<std::unique_ptr<Solar::BaseSystem>> systems;
		
		b2WorldDef worldDef;
		b2WorldId worldId;
	};
}