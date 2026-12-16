#include "BaseApplication.h"
#include "Engine.h"
#include "entt/entt.hpp"
#include "Scene.h"
#include "ResourceManager.h"

namespace Solar {

	BaseApplication::BaseApplication() = default;
	BaseApplication::~BaseApplication() = default;

	void BaseApplication::InitApplication(Engine& engine) {

	}

	void BaseApplication::HandleInput(Engine& engine, TimeManager& time)
	{
		if (currentScene) {
			currentScene->HandleInput(engine, time);
		}
	}

	void BaseApplication::Update(Engine& engine, TimeManager& time) {
		if (currentScene) {
			currentScene->Update(engine, time);
		}
	}

	void BaseApplication::Render(Engine& engine, TimeManager& time) {
		if (currentScene) {
			currentScene->Render(engine, time);
		}

	}

	void BaseApplication::ImGuiRender(Engine& engine, TimeManager& time)
	{
		if (currentScene) {
			currentScene->ImGuiRender(engine, time);
		}
	}

	void BaseApplication::EndApplication(Engine& engine) {
		currentScene->End(engine);
		currentScene.reset();
		endApp = true;
	}
}