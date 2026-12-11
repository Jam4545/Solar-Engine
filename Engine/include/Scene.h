#pragma once
#include <vector>
#include <memory>
#include <entt/entt.hpp>
#include "System.h"

namespace Solar {

	class Scene
	{
	public:
		Scene();
		virtual void Init();

		virtual void HandleInput();
		virtual void Update();
		virtual void Render();
		virtual void ImGuiRender();

		entt::registry registry;
		std::vector<std::unique_ptr<Solar::BaseSystem>> systems;
	};
}