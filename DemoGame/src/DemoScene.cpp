#include "DemoScene.h"

#include "Components/PlayerInputComponent.h"
#include "Systems/PlayerInputSystem.h"

void DemoScene::Begin(Solar::Engine& engine) {

	systems.push_back(std::make_unique<Solar::RenderSystem>());
	auto& OCS = engine.GetOCS();
	testObj = OCS.CreateGameObject(registry);

	auto& trans = OCS.AddComponent<Solar::Transform>(registry, testObj);
	trans.translation = { 100.f, 100.f };
	trans.scale = { 200.f, 200.f };

	OCS.AddComponent<Solar::RenderComponent>(registry, testObj, engine.GetRenderer(), "Resources/cat.png");
	OCS.AddComponent<PlayerInputComponent>(registry, testObj);

	systems.push_back(std::make_unique<Solar::RenderSystem>());
	systems.push_back(std::make_unique<PlayerInputSystem>(engine.GetInputManager()));
}

void DemoScene::HandleInput(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::HandleInput(engine, time);
}

void DemoScene::Update(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Update(engine, time);
	if (engine.GetInputManager().IsKeyDown(Solar::Key::SPACE)) {
		engine.GetOCS().DestroyGameObject(registry, testObj);
	}
}

void DemoScene::Render(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Render(engine, time);
}

void DemoScene::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::ImGuiRender(engine, time);
}