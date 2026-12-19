#include "TitleScreenScene.h"

#include "DemoScene.h"
#include "Components/FlickerComponent.h"
#include "Systems/FlickerSystem.h"

void TitleScreenScene::Begin() {

	// Default scene function
	Scene::Begin();

	// Load textures
	auto& resources = Solar::Engine::GetResourceManager();
	resources.LoadTexture("logo", "Resources/TitleScreen.png");
	resources.LoadTexture("pressSpace", "Resources/pressSpace.png");

	// Set background colour
	Solar::Engine::GetRenderer().SetBackGroundColour(float4(0.f, 0.f, 0.f, 1.f));

	// Load systems
	systems.push_back(std::make_unique<FlickerSystem>());

	// Create objects
	auto& ECS = Solar::Engine::GetECS();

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

void TitleScreenScene::HandleInput() {
	Scene::HandleInput();
	auto& input = Solar::Engine::GetInputManager();
	if (input.IsKeyPressed(Solar::Key::SPACE)) {
		Solar::Engine::GetSceneManager().SwitchScenes<DemoScene>();
	}
}

void TitleScreenScene::Update() {
	Scene::Update();
}

void TitleScreenScene::Render() {
	Scene::Render();
}

void TitleScreenScene::ImGuiRender() {
	Scene::ImGuiRender();
}

void TitleScreenScene::End() {
	Scene::End();
	Solar::Engine::GetResourceManager().UnloadAll();
}