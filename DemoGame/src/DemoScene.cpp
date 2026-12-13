#include "DemoScene.h"

#include "Components/PlayerInputComponent.h"
#include "Systems/PlayerInputSystem.h"

void DemoScene::Begin(Solar::Engine& engine) {

	Scene::Begin(engine);

	auto& resources = engine.GetResourceManager();

	resources.LoadTexture("cat", "Resources/cat.png");
	resources.LoadTexture("catty", "Resources/catty.png");
	resources.LoadTexture("transparentCat", "Resources/catTransparent.png");

	auto& OCS = engine.GetOCS();

	// Create object 1
	{
		testObj = OCS.CreateGameObject(registry);

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, testObj);
		trans.translation = { 100.f, 100.f };
		trans.scale = { 200.f, 200.f };

		auto& Col = OCS.AddComponent<Solar::BoxColliderComponent>(registry, testObj);

		OCS.AddComponent<Solar::RenderComponent>(registry, testObj, "cat", 5);
		OCS.AddComponent<PlayerInputComponent>(registry, testObj);
		OCS.AddComponent<Solar::ParentChildComponent>(registry, testObj);

		// Create object 2
		childTestObj = OCS.CreateGameObject(registry);
	}

	auto& trans2 = OCS.AddComponent<Solar::Transform>(registry, childTestObj);
	trans2.scale = { 500.f, 500.f };

	OCS.AddComponent<Solar::RenderComponent>(registry, childTestObj, "transparentCat", 1);

	auto& pc2 = OCS.AddComponent<Solar::ParentChildComponent>(registry, childTestObj, testObj);
	pc2.inheritTranslation = true;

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

	if (engine.GetInputManager().IsKeyDown(Solar::Key::S)) {
		engine.GetResourceManager().UnloadAll();
	}

	if (engine.GetInputManager().IsKeyPressed(Solar::Key::W)) {
		auto& renderComp = engine.GetOCS().GetComponent<Solar::RenderComponent>(registry, testObj);
		renderComp.flipVertical = !renderComp.flipVertical;
	}

	engine.GetResourceManager();
}

void DemoScene::Render(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Render(engine, time);
}

void DemoScene::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::ImGuiRender(engine, time);
}