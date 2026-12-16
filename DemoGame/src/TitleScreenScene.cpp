#include "TitleScreenScene.h"

#include "DemoScene.h"
#include "Components/FlickerComponent.h"
#include "Systems/FlickerSystem.h"

void TitleScreenScene::Begin(Solar::Engine& engine) {

	// Default scene function
	Scene::Begin(engine);

	// Load textures
	auto& resources = engine.GetResourceManager();
	resources.LoadTexture("logo", "Resources/TitleScreen.png");
	resources.LoadTexture("pressSpace", "Resources/pressSpace.png");

	// Set background colour
	engine.GetRenderer().SetBackGroundColour(float4(0.f, 0.f, 0.f, 1.f));

	// Load systems
	systems.push_back(std::make_unique<FlickerSystem>());

	// Create objects
	auto& ECS = engine.GetECS();

	logo = ECS.CreateGameObject(registry);
	auto& logoTrans = ECS.AddComponent<Solar::Transform>(registry, logo);
	logoTrans.SetPosition({ 600, 350 });
	logoTrans.SetScale({ 800, 500 });

	auto& renderComp = ECS.AddComponent<Solar::RenderComponent>(registry, logo);
	renderComp.tex = "logo";

	startButton = ECS.CreateGameObject(registry);
	auto& buttTrans = ECS.AddComponent<Solar::Transform>(registry, startButton);
	buttTrans.SetPosition({ 600, 700 });
	buttTrans.SetScale({ 900, 100 });

	auto& buttRend = ECS.AddComponent<Solar::RenderComponent>(registry, startButton, "pressSpace");
	ECS.AddComponent<FlickerComponent>(registry, startButton);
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

void TitleScreenScene::End(Solar::Engine& engine) {
	Scene::End(engine);
	engine.GetResourceManager().UnloadAll();
}