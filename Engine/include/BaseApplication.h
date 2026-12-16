#pragma once
#include <memory>
#include <entt/entt.hpp>
#include "imgui.h"
#include "Scene.h"
#include "TimeManager.h"

namespace Solar {
	class Engine;

	class BaseApplication {
	protected:

	public:
		BaseApplication();
		~BaseApplication();

		void InitApplication(Engine& engine);
		virtual void Begin(Engine& engine) = 0;

		virtual void HandleInput(Engine& engine, TimeManager& time);
		virtual void Update(Engine& engine, TimeManager& time);
		virtual void Render(Engine& engine, TimeManager& time);
		virtual void ImGuiRender(Engine& engine, TimeManager& time);

		bool IsEnded() { return endApp; };
		virtual void EndApplication(Engine& engine);

		std::unique_ptr<Scene> currentScene;

	private:
		bool endApp = false;
	};
}