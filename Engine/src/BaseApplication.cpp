#include "BaseApplication.h"
#include "BaseApplication.h"
#include "BaseApplication.h"
#include "Engine.h"
#include "entt/entt.hpp"
#include "Scene.h"

namespace Solar {

	BaseApplication::BaseApplication() = default;
	BaseApplication::~BaseApplication() = default;

	void BaseApplication::InitApplication(Engine& engine) {

	}

	void BaseApplication::HandleInput(Engine& engine)
	{
		if (currentScene) {
			currentScene->HandleInput();
		}
	}

	void BaseApplication::Update(Engine& engine) {
		if (currentScene) {
			currentScene->Update();
		}
	}

	void BaseApplication::Render(Engine& engine) {
		if (currentScene) {
			currentScene->Render();
		}

	}
	void Solar::BaseApplication::ImGuiRender(Engine& engine)
	{
		if (currentScene) {
			currentScene->ImGuiRender();
		}
	}
}