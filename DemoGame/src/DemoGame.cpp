#include "DemoGame.h"

#include "Solar.h"

#include "Components/PlayerInputComponent.h"
#include "Systems/PlayerInputSystem.h"

void Demo::DemoGame::Begin(Solar::Engine& engine)
{
	currentScene = new Solar::Scene();
	auto& OCS = engine.GetOCS();
	auto testObj = OCS.CreateGameObject(currentScene->registry);

	auto& trans = OCS.AddComponent<Solar::Transform>(currentScene->registry, testObj);
	trans.translation = { 100.f, 100.f };
	trans.scale = { 200.f, 200.f };
	
	OCS.AddComponent<Solar::RenderComponent>(currentScene->registry, testObj, engine.GetRenderer(), "Resources/cat.png");
	OCS.AddComponent<PlayerInputComponent>(currentScene->registry, testObj);

	currentScene->systems.push_back(std::make_unique<Solar::RenderSystem>());
	currentScene->systems.push_back(std::make_unique<PlayerInputSystem>(engine.GetInputManager()));
}

void Demo::DemoGame::HandleInput(Solar::Engine& engine)
{
	BaseApplication::HandleInput(engine);
}

void Demo::DemoGame::Update(Solar::Engine& engine)
{
	BaseApplication::Update(engine);
}

void Demo::DemoGame::Render(Solar::Engine& engine)
{
	BaseApplication::Render(engine);
}

void Demo::DemoGame::ImGuiRender(Solar::Engine& engine) {
	BaseApplication::ImGuiRender(engine);

	ImGui::Begin("ImGuiWindow");


	ImGui::End();

}