#include "DemoScene.h"

#include "Components/PlayerInputComponent.h"
#include "Systems/PlayerInputSystem.h"
#include "Components/PlayerMovementComponent.h"
#include "Systems/BallSpawnerSystem.h"
#include "Components/LevelFinishComponent.h"
#include "Systems/LevelFinishSystem.h"

void DemoScene::Begin(Solar::Engine& engine) {

	// Default scene function
	Scene::Begin(engine);

	// Set background col
	engine.GetRenderer().SetBackGroundColour(float4(128.0f, 128.5f, 128.5f, 255.f));

	// Load textures
	auto& resources = engine.GetResourceManager();

	resources.LoadTexture("cat", "Resources/cat.png");
	resources.LoadTexture("catty", "Resources/catty.png");
	resources.LoadTexture("transparentCat", "Resources/catTransparent.png");
	resources.LoadTexture("check", "Resources/finish.png");
	resources.LoadTexture("ball1", "Resources/spriteBall.png");
	resources.LoadTexture("ball2", "Resources/spriteBall2.png");

	// Systems
	systems.push_back(std::make_unique<PlayerInputSystem>(engine.GetInputManager()));
	systems.push_back(std::make_unique<BallSpawnerSystem>(engine.GetECS(), engine.GetInputManager(), worldId));
	systems.push_back(std::make_unique<LevelFinishSystem>(engine.GetInputManager()));

	auto& OCS = engine.GetECS();

	// Create player object
	{
		player = OCS.CreateGameObject(registry, "player");

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, player);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(registry, player, worldId, player);
		col.SetBodyType(b2BodyType::b2_dynamicBody);
		col.shapeDef.material.friction = 1.f;
		col.shapeDef.density = 10.f;
		col.SetLockRotation(true);
		trans.SetPosition({ 400.f, 0.f });
		trans.SetScale({ 200.f, 200.f });
		col.SetBoxCollider(trans.GetScale());

		trans.BindToB2Body(&col.bodyId);

		OCS.AddComponent<Solar::RenderComponent>(registry, player, "cat", 5);
		OCS.AddComponent<PlayerInputComponent>(registry, player);
		OCS.AddComponent<Solar::ParentChildComponent>(registry, player);
		OCS.AddComponent<PlayerMovementComponent>(registry, player);
	}

	// Create object 2
	{

		playerChild = OCS.CreateGameObject(registry);


		auto& trans2 = OCS.AddComponent<Solar::Transform>(registry, playerChild);
		trans2.SetScale({ 500.f, 500.f });

		OCS.AddComponent<Solar::RenderComponent>(registry, playerChild, "transparentCat", 1);

		auto& pc2 = OCS.AddComponent<Solar::ParentChildComponent>(registry, playerChild, player);
		pc2.inheritTranslation = true;
	}

	// Create floor objects
	{
		floorObj1 = OCS.CreateGameObject(registry, "floor");

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, floorObj1);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(registry, floorObj1, worldId, floorObj1);

		
		trans.BindToB2Body(&col.bodyId);
		col.SetBodyType(b2BodyType::b2_staticBody);

		trans.SetPosition(float2(400.f, 800.f));
		trans.SetScale(float2(800.f, 100.f));
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(registry, floorObj1);
		rend.tex = "catty";
	}

	{
		floorObj2 = OCS.CreateGameObject(registry, "floor");

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, floorObj2);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(registry, floorObj2, worldId, floorObj2);


		trans.BindToB2Body(&col.bodyId);
		col.SetBodyType(b2BodyType::b2_staticBody);

		trans.SetPosition(float2(1218.f, 628.f));
		trans.SetScale(float2(800.f, 100.f));
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(registry, floorObj2);
		rend.tex = "catty";
	}

	{
		floorObj3 = OCS.CreateGameObject(registry, "floor");

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, floorObj3);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(registry, floorObj3, worldId, floorObj3);


		trans.BindToB2Body(&col.bodyId);
		col.SetBodyType(b2BodyType::b2_staticBody);

		trans.SetPosition(float2(120.f,384.f));
		trans.SetScale(float2(800.f, 100.f));
		trans.SetRotationAngleDegrees(12.f);
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(registry, floorObj3);
		rend.tex = "catty";
	}
	// Create finish object
	{
		finishBox = OCS.CreateGameObject(registry, "finish");

		auto& trans = OCS.AddComponent<Solar::Transform>(registry, finishBox);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(registry, finishBox, worldId, finishBox);
		col.SetBodyType(b2BodyType::b2_staticBody);
		col.SetIsSensor(true);
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(registry, finishBox, "check");

		OCS.AddComponent<LevelFinishComponent>(registry, finishBox);
	}
}

void DemoScene::HandleInput(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::HandleInput(engine, time);

	if (engine.GetInputManager().IsKeyPressed(Solar::Key::S)) {
		entt::entity player = engine.GetECS().GetAnyObjectByTag(registry, "player");
		auto& renderComp = engine.GetECS().GetComponent<Solar::RenderComponent>(registry, player);
		renderComp.flipVertical = !renderComp.flipVertical;
	}
}

void DemoScene::Update(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Update(engine, time);
}

void DemoScene::Render(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Render(engine, time);
}

void DemoScene::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::ImGuiRender(engine, time);

	ImGui::Begin("Test window");
	ImGui::Text("Left click to spawn a small sprite ball!");
	ImGui::Text("Right click to spawn a big sprite ball!");
	ImGui::Text("Esc to end game");
	{

		auto& trans = engine.GetECS().GetComponent<Solar::Transform>(registry, floorObj1);
		auto translation = trans.GetPosition();
		auto scale = trans.GetScale();
		auto angle = trans.GetRotationAngleDegrees();

		ImGui::SliderFloat2("Floor 1 pos", &translation.x, 0.f, 2000.f);
		/*ImGui::SliderFloat2("Floor 1 size", &scale.x, 1.f, 800.f);*/
		ImGui::SliderFloat("Floor 1 angle", &angle, -180.f, 180.f);

		trans.SetPosition(translation);

		auto& col1 = engine.GetECS().GetComponent<Solar::ColliderComponent>(registry, floorObj1);
		//trans.SetRotationAngleDegrees(angle);
	}

	{

		//auto& trans = engine.GetECS().GetComponent<Solar::Transform>(registry, floorObj2);
		//auto translation = trans.GetPosition();
		//auto scale = trans.GetScale();
		//auto angle = trans.GetRotationAngleDegrees();

		//ImGui::SliderFloat2("Floor 2 pos", &translation.x, 0.f, 2000.f);
		//ImGui::SliderFloat2("Floor 2 size", &scale.x, 1.f, 800.f);
		//ImGui::SliderFloat("Floor 2 angle", &angle, -180.f, 180.f);

		//trans.SetPosition(translation);
		//trans.SetScale(scale);

		//auto& col1 = engine.GetECS().GetComponent<Solar::ColliderComponent>(registry, floorObj2);
		//col1.SetBoxCollider(trans.GetScale());
		//trans.SetRotationAngleDegrees(angle);
	}

	{

		//auto& trans = engine.GetECS().GetComponent<Solar::Transform>(registry, floorObj3);
		//auto translation = trans.GetPosition();
		//auto scale = trans.GetScale();
		//auto angle = trans.GetRotationAngleDegrees();

		//ImGui::SliderFloat2("Floor 3 pos", &translation.x, 0.f, 2000.f);
		//ImGui::SliderFloat2("Floor 3 size", &scale.x, 1.f, 800.f);
		//ImGui::SliderFloat("Floor 3 angle", &angle, -180.f, 180.f);

		//trans.SetPosition(translation);
		//trans.SetScale(scale);

		//auto& col1 = engine.GetECS().GetComponent<Solar::ColliderComponent>(registry, floorObj3);
		//col1.SetBoxCollider(trans.GetScale());
		//trans.SetRotationAngleDegrees(angle);
	}
	ImGui::End();
}