#pragma once
#include <memory>
#include <entt/entt.hpp>
#include "imgui.h"
#include "Scene.h"
#include "TimeManager.h"

namespace Solar {
	class Engine;

	class BaseApplication {
	public:
		BaseApplication();
		~BaseApplication();

		virtual void InitApplication();
		virtual void EndApplication();

	protected:

		virtual void Begin() = 0;

		virtual void HandleInput();
		virtual void Update();
		virtual void Render();
		virtual void ImGuiRender();

		virtual void End() {};

	private:
		bool IsEnded() { return endApp; };

		std::unique_ptr<Scene> currentScene;
		bool endApp = false;

		friend class SceneManager;
		friend class Engine;
	};
}