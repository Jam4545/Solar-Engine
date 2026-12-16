#include "TitleScreenScene.h"

#include "DemoScene.h"

void TitleScreenScene::Begin(Solar::Engine& engine) {

	// Default scene function
	Scene::Begin(engine);

	// Load textures
	auto& resources = engine.GetResourceManager();
	resources.LoadTexture("logo", "Resources/TitleScreen.png");

	// Create objects
	auto& ECS = engine.GetECS();

	logo = ECS.CreateGameObject(registry);
	auto& logoTrans = ECS.AddComponent<Solar::Transform>(registry, logo);
	logoTrans.SetPosition({ 400, 400 });

	auto& renderComp = ECS.AddComponent<Solar::RenderComponent>(registry, logo);
	renderComp.tex = "logo";
}

void TitleScreenScene::HandleInput(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::HandleInput(engine, time);
	auto& input = engine.GetInputManager();
	if (input.IsKeyPressed(Solar::Key::SPACE)) {
		engine.GetSceneManager().SwitchScenes<DemoScene>();
	}
}

void TitleScreenScene::Update(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Update(engine, time);
}

void TitleScreenScene::Render(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Render(engine, time);
}

void TitleScreenScene::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::ImGuiRender(engine, time);
}