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

		void InitApplication();
		virtual void Begin() = 0;

		virtual void HandleInput();
		virtual void Update();
		virtual void Render();
		virtual void ImGuiRender();

		virtual void End() = 0;

		bool IsEnded() { return endApp; };
		virtual void EndApplication();

		std::unique_ptr<Scene> currentScene;

	private:
		bool endApp = false;
	};
}