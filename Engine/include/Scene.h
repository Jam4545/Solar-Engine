#pragma once
#include <vector>
#include <memory>
#include <entt/entt.hpp>
#include "Systems/System.h"
#include "TimeManager.h"
#include <box2d/box2d.h>
#include "SolarTypes.h"

namespace Solar {

	class Scene
	{
	public:
		Scene();
		virtual void Begin();

		virtual void HandleInput();
		virtual void Update();
		virtual void Render();
		virtual void ImGuiRender();

		virtual void End();

		entt::registry registry;

		float2 cameraPosition = float2(100.f, 100.f);

		// Vector of systems, should already contain: RenderSystem, ParentChildSystem and PhysicsSystem
		std::vector<std::unique_ptr<Solar::BaseSystem>> systems;
		
		b2WorldDef worldDef;
		b2WorldId worldId;

	private:
		bool switching = false;

		void SetGravity(float2 gravity);

		friend class SceneManager;
	};
}