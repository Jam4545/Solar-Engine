#include "BaseApplication.h"
#include "Engine.h"
#include "entt/entt.hpp"
#include "Scene.h"
#include "ResourceManager.h"

namespace Solar {

	BaseApplication::BaseApplication() = default;
	BaseApplication::~BaseApplication() = default;

	void BaseApplication::InitApplication() {

	}

	void BaseApplication::HandleInput()
	{
		if (currentScene) {
			currentScene->HandleInput();
		}
	}

	void BaseApplication::Update() {
		if (currentScene) {
			currentScene->Update();
		}
	}

	void BaseApplication::Render() {
		if (currentScene) {
			currentScene->Render();
		}

	}

	void BaseApplication::ImGuiRender()
	{
		if (currentScene) {
			currentScene->ImGuiRender();
		}
	}

	void BaseApplication::EndApplication() {
		std::cout << "Ending Application... ";
		currentScene->End();
		currentScene.reset();
		endApp = true;
		End();
		std::cout << "Done\n";
	}
}