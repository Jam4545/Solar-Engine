#include "DemoScene2.h"

#include "Components/PlayerInputComponent.h"
#include "Systems/PlayerInputSystem.h"
#include "Components/PlayerMovementComponent.h"
#include "Systems/BallSpawnerSystem.h"
#include "Components/LevelFinishComponent.h"
#include "Systems/LevelFinishSystem.h"
#include "Systems/DeletionPlaneSystem.h"
#include "Components/CameraFollowComponent.h"

void DemoScene2::Begin() {

	// Default scene function
	Scene::Begin();

	// Set background col
	Solar::Engine::GetRenderer().SetBackGroundColour(float4(128.0f, 128.5f, 128.5f, 255.f));

	// Load textures
	auto& resources = Solar::Engine::GetResourceManager();

	resources.LoadTexture("cat", "Resources/cat.png");
	resources.LoadTexture("grass", "Resources/grass.jpg");
	resources.LoadTexture("transparentCat", "Resources/catTransparent.png");
	resources.LoadTexture("check", "Resources/finish.png");
	resources.LoadTexture("ball1", "Resources/spriteBall.png");
	resources.LoadTexture("ball2", "Resources/spriteBall2.png");

	// Systems
	systems.push_back(std::make_unique<PlayerInputSystem>());
	systems.push_back(std::make_unique<BallSpawnerSystem>(worldId));
	systems.push_back(std::make_unique<LevelFinishSystem>());
	systems.push_back(std::make_unique<DeletionPlaneSystem>());

	auto& OCS = Solar::Engine::GetECS();

	// Create player object
	{
		player = OCS.CreateGameObject("player");

		auto& trans = OCS.AddComponent<Solar::Transform>(player);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(player, worldId, player);
		col.SetBodyType(b2BodyType::b2_dynamicBody);
		col.shapeDef.material.friction = 1.f;
		col.shapeDef.density = 10.f;
		col.SetLockRotation(true);
		trans.SetPosition({ 400.f, 0.f });
		trans.SetScale({ 200.f, 200.f });
		col.SetBoxCollider(trans.GetScale());

		trans.BindToB2Body(&col.bodyId);

		OCS.AddComponent<Solar::RenderComponent>( player, "transparentCat", 5);
		OCS.AddComponent<PlayerInputComponent>(player);
		OCS.AddComponent<Solar::ParentChildComponent>(player);
		OCS.AddComponent<PlayerMovementComponent>(player);
		OCS.AddComponent<Solar::CameraFollowComponent>(player, true);
	}

	// Create object 2
	{

		playerChild = OCS.CreateGameObject();


		auto& trans2 = OCS.AddComponent<Solar::Transform>(playerChild);
		trans2.SetScale({ 50.f, 50.f });

		auto& renderComp =OCS.AddComponent<Solar::RenderComponent>(playerChild, "transparentCat", 2);
		auto& pc2 = OCS.AddComponent<Solar::ParentChildComponent>(playerChild, player);
		pc2.inheritTranslation = true;
	}

	// Create floor objects
	{
		floorObj1 = OCS.CreateGameObject("floor");

		auto& trans = OCS.AddComponent<Solar::Transform>(floorObj1);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(floorObj1, worldId, floorObj1);

		
		trans.BindToB2Body(&col.bodyId);
		col.SetBodyType(b2BodyType::b2_staticBody);

		trans.SetPosition(float2(400.f, 800.f));
		trans.SetScale(float2(800.f, 100.f));
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(floorObj1);
		rend.tex = "grass";
	}

	{
		floorObj2 = OCS.CreateGameObject("floor");

		auto& trans = OCS.AddComponent<Solar::Transform>(floorObj2);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(floorObj2, worldId, floorObj2);


		trans.BindToB2Body(&col.bodyId);
		col.SetBodyType(b2BodyType::b2_staticBody);

		trans.SetPosition(float2(1218.f, 628.f));
		trans.SetScale(float2(800.f, 100.f));
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(floorObj2);
		rend.tex = "grass";
	}

	{
		floorObj3 = OCS.CreateGameObject("floor");

		auto& trans = OCS.AddComponent<Solar::Transform>(floorObj3);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(floorObj3, worldId, floorObj3);


		trans.BindToB2Body(&col.bodyId);
		col.SetBodyType(b2BodyType::b2_staticBody);

		trans.SetPosition(float2(120.f,384.f));
		trans.SetScale(float2(800.f, 100.f));
		trans.SetRotationAngleDegrees(12.f);
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(floorObj3);
		rend.tex = "grass";
	}
	// Create finish object
	{
		finishBox = OCS.CreateGameObject("finish");

		auto& trans = OCS.AddComponent<Solar::Transform>(finishBox);
		auto& col = OCS.AddComponent<Solar::ColliderComponent>(finishBox, worldId, finishBox);
		col.SetBodyType(b2BodyType::b2_staticBody);
		col.SetIsSensor(true);
		col.SetBoxCollider(trans.GetScale());

		auto& rend = OCS.AddComponent<Solar::RenderComponent>(finishBox, "check");

		OCS.AddComponent<LevelFinishComponent>(finishBox);
	}
}

void DemoScene2::HandleInput() {
	Scene::HandleInput();

	if (Solar::Engine::GetInputManager().IsKeyPressed(Solar::Key::S)) {
		entt::entity player = Solar::Engine::GetECS().GetAnyObjectByTag("player");
		auto& renderComp = Solar::Engine::GetECS().GetComponent<Solar::RenderComponent>(player);
		renderComp.flipVertical = !renderComp.flipVertical;
	}
}

void DemoScene2::Update() {
	Scene::Update();
}

void DemoScene2::Render() {
	Scene::Render();
}

void DemoScene2::ImGuiRender() {
	Scene::ImGuiRender();

	ImGui::Begin("Test window");
	ImGui::Text("Left click to spawn a small sprite ball!");
	ImGui::Text("Right click to spawn a big sprite ball!");
	ImGui::Text("Esc to end game");
	{

		auto& trans = Solar::Engine::GetECS().GetComponent<Solar::Transform>(floorObj1);
		auto translation = trans.GetPosition();
		auto angle = trans.GetRotationAngleDegrees();

		ImGui::SliderFloat2("Floor 1 pos", &translation.x, 0.f, 2000.f);
		ImGui::SliderFloat("Floor 1 angle", &angle, -180.f, 180.f);

		trans.SetPosition(translation);

		auto& col1 = Solar::Engine::GetECS().GetComponent<Solar::ColliderComponent>(floorObj1);
		trans.SetRotationAngleDegrees(angle);
	}

	{

		auto& trans = Engine::GetECS().GetComponent<Solar::Transform>(floorObj2);
		auto translation = trans.GetPosition();
		auto angle = trans.GetRotationAngleDegrees();

		ImGui::SliderFloat2("Floor 2 pos", &translation.x, 0.f, 2000.f);
		ImGui::SliderFloat("Floor 2 angle", &angle, -180.f, 180.f);

		trans.SetPosition(translation);

		auto& col1 = Engine::GetECS().GetComponent<Solar::ColliderComponent>(floorObj2);
		trans.SetRotationAngleDegrees(angle);
	}

	{

		auto& trans = Engine::GetECS().GetComponent<Solar::Transform>(floorObj3);
		auto translation = trans.GetPosition();
		auto angle = trans.GetRotationAngleDegrees();

		ImGui::SliderFloat2("Floor 3 pos", &translation.x, 0.f, 2000.f);
		ImGui::SliderFloat("Floor 3 angle", &angle, -180.f, 180.f);

		trans.SetPosition(translation);
		trans.SetRotationAngleDegrees(angle);
	}
	ImGui::End();
}

void DemoScene2::End() {
	Solar::Scene::End();
}