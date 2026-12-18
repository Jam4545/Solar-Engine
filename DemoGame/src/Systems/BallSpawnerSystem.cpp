#include "Systems/BallSpawnerSystem.h"

void BallSpawnerSystem::HandleInput(entt::registry& reg, Solar::TimeManager& time) {
	if (input.IsMouseButtonPressed(Solar::MouseButton::LEFT_BUTTON)) {
		CreateLightBall(reg);
	}

	if (input.IsMouseButtonPressed(Solar::MouseButton::RIGHT_BUTTON)) {
		CreateHeavyBall(reg);
	}
}

void BallSpawnerSystem::CreateLightBall(entt::registry& reg) {
	auto ball = ECS.CreateGameObject(reg);
	auto& transComp = ECS.AddComponent<Solar::Transform>(reg, ball);
	auto& colComp = ECS.AddComponent<Solar::ColliderComponent>(reg, ball, worldId, &ball);
	colComp.shapeDef.density = 0.5f;
	transComp.BindToB2Body(&colComp.bodyId);
	transComp.SetPosition(input.GetMousePos());
	transComp.SetScale(float2(50.f, 50.f));
	colComp.SetCircleCollider(transComp.GetScale().x / 2);

	ECS.AddComponent<Solar::RenderComponent>(reg, ball, "ball2");
}

void BallSpawnerSystem::CreateHeavyBall(entt::registry& reg) {
	auto ball = ECS.CreateGameObject(reg);
	auto& transComp = ECS.AddComponent<Solar::Transform>(reg, ball);
	auto& colComp = ECS.AddComponent<Solar::ColliderComponent>(reg, ball, worldId, &ball);
	colComp.shapeDef.density = 50.f;
	transComp.BindToB2Body(&colComp.bodyId);
	transComp.SetPosition(input.GetMousePos());
	transComp.SetScale(float2(100.f, 100.f));
	colComp.SetCircleCollider(transComp.GetScale().x / 2);

	ECS.AddComponent<Solar::RenderComponent>(reg, ball, "ball1");
}