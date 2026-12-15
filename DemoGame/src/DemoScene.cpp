#include "DemoScene.h"

#include "Components/PlayerInputComponent.h"
#include "Systems/PlayerInputSystem.h"

void DemoScene::Begin(Solar::Engine& engine) {

	// Default scene function
	Scene::Begin(engine);

	// Load textures
	auto& resources = engine.GetResourceManager();

	resources.LoadTexture("cat", "Resources/cat.png");
	resources.LoadTexture("catty", "Resources/catty.png");
	resources.LoadTexture("transparentCat", "Resources/catTransparent.png");

	// Systems
	systems.push_back(std::make_unique<PlayerInputSystem>(engine.GetInputManager()));


	auto& OCS = engine.GetOCS();

	// Create object 1
	{
		testObj = OCS.CreateGameObject(registry);

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, testObj);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(registry, testObj, worldId);
		col.SetBodyType(b2BodyType::b2_dynamicBody);

		trans.SetPosition({ 400.f, 0.f });
		trans.SetScale({ 200.f, 200.f });
		col.SetBoxCollider(trans.GetScale());

		trans.BindToB2Body(&col.bodyId);

		OCS.AddComponent<Solar::RenderComponent>(registry, testObj, "cat", 5);
		OCS.AddComponent<PlayerInputComponent>(registry, testObj);
		OCS.AddComponent<Solar::ParentChildComponent>(registry, testObj);

	}

	// Create object 2
	{

		childTestObj = OCS.CreateGameObject(registry);


		auto& trans2 = OCS.AddComponent<Solar::Transform>(registry, childTestObj);
		trans2.SetScale({ 500.f, 500.f });

		OCS.AddComponent<Solar::RenderComponent>(registry, childTestObj, "transparentCat", 1);

		auto& pc2 = OCS.AddComponent<Solar::ParentChildComponent>(registry, childTestObj, testObj);
		pc2.inheritTranslation = true;
	}

	// Create object 3
	{
		floorObj = OCS.CreateGameObject(registry);

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, floorObj);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(registry, floorObj, worldId);

		
		trans.BindToB2Body(&col.bodyId);
		col.SetBodyType(b2BodyType::b2_staticBody);

		trans.SetPosition(float2(200.f, 600.f));
		trans.SetScale(float2(800.f, 100.f));
		col.SetBoxCollider(float2(800.f, 400.f));

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(registry, floorObj);
		rend.tex = "catty";
	}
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

	auto& catCol = engine.GetOCS().GetComponent<Solar::ColliderComponent>(registry, testObj);
	if (engine.GetInputManager().IsKeyDown(Solar::Key::UP)) {
		b2Body_ApplyForce(catCol.bodyId, b2Vec2(20, -10), b2Pos(0.5, 0.5), false);
	}

	auto& trans = engine.GetOCS().GetComponent<Solar::Transform>(registry, floorObj);
	auto& col = engine.GetOCS().GetComponent<Solar::ColliderComponent>(registry, floorObj);
	//col.SetBoxCollider(trans.scale);
	engine.GetResourceManager();
}

void DemoScene::Render(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Render(engine, time);
}

void DemoScene::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::ImGuiRender(engine, time);
	ImGui::Begin("ImGuiWindow");

	ImGui::Text(("FPS: " + std::to_string(engine.GetTimeManager().FPS())).c_str());
	//ImGui::Text(("Delta time: " + std::to_string(engine.GetTimeManager().DeltaTime())).c_str());

	auto& trans = engine.GetOCS().GetComponent<Solar::Transform>(registry, floorObj);

	//ImGui::SliderFloat2("Floor pos", &trans.translation.x, 0.f, 800.f);
	//ImGui::SliderFloat2("Floor size", &trans.scale.x, 0.f, 800.f);

	ImGui::End();
}