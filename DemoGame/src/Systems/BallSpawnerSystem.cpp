#include "Systems/BallSpawnerSystem.h"
#include "Components/DeletionPlaneComponent.h"

void BallSpawnerSystem::HandleInput(entt::registry& reg) {
	if (Solar::Engine::GetInputManager().IsMouseButtonPressed(Solar::MouseButton::LEFT_BUTTON)) {
		CreateLightBall(reg);
		std::cout << "Light ball created!\n";
	}

	if (Solar::Engine::GetInputManager().IsMouseButtonPressed(Solar::MouseButton::RIGHT_BUTTON)) {
		CreateHeavyBall(reg);
		std::cout << "Heavy ball created!\n";
	}
}

void BallSpawnerSystem::CreateLightBall(entt::registry& reg) {
	auto ball = Engine::GetECS().CreateGameObject();
	auto& transComp = Engine::GetECS().AddComponent<Solar::Transform>(ball);
	auto& colComp = Engine::GetECS().AddComponent<Solar::ColliderComponent>(ball, worldId, ball);
	Engine::GetECS().AddComponent<DeletionPlaneComponent>(ball);
	colComp.shapeDef.density = 5.f;
	transComp.BindToB2Body(&colComp.bodyId);
	transComp.SetPosition(Solar::Engine::GetInputManager().GetMouseWorldPos());
	transComp.SetScale(float2(50.f, 50.f));
	colComp.SetCircleCollider(transComp.GetScale().x / 2);

	Solar::Engine::GetECS().AddComponent<Solar::RenderComponent>(ball, "ball2");
}

void BallSpawnerSystem::CreateHeavyBall(entt::registry& reg) {
	auto ball = Solar::Engine::GetECS().CreateGameObject();
	auto& transComp = Solar::Engine::GetECS().AddComponent<Solar::Transform>( ball);
	auto& colComp = Solar::Engine::GetECS().AddComponent<Solar::ColliderComponent>(ball, worldId, ball);
	Engine::GetECS().AddComponent<DeletionPlaneComponent>(ball);
	colComp.shapeDef.density = 50.f;
	transComp.BindToB2Body(&colComp.bodyId);
	transComp.SetPosition(Solar::Engine::GetInputManager().GetMouseWorldPos());
	transComp.SetScale(float2(100.f, 100.f));
	colComp.SetCircleCollider(transComp.GetScale().x / 2);

	Solar::Engine::GetECS().AddComponent<Solar::RenderComponent>(ball, "ball1");
}