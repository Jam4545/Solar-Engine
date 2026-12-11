#pragma once
#include <memory>
#include <entt/entt.hpp>
#include "imgui.h"
#include "Scene.h"

namespace Solar {
	class Engine;

	class BaseApplication {
	protected:

	public:
		BaseApplication();
		~BaseApplication();

		void InitApplication(Engine& engine);
		virtual void Begin(Engine& engine) = 0;

		virtual void HandleInput(Engine& engine);
		virtual void Update(Engine& engine);
		virtual void Render(Engine& engine);
		virtual void ImGuiRender(Engine& engine);

		Scene* currentScene;
	};
}