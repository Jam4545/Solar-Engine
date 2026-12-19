#include "Systems/BallSpawnerSystem.h"

void BallSpawnerSystem::HandleInput(entt::registry& reg, Solar::TimeManager& time) {
	if (Solar::Engine::GetInputManager().IsMouseButtonPressed(Solar::MouseButton::LEFT_BUTTON)) {
		CreateLightBall(reg);
	}

	if (Solar::Engine::GetInputManager().IsMouseButtonPressed(Solar::MouseButton::RIGHT_BUTTON)) {
		CreateHeavyBall(reg);
	}
}

void BallSpawnerSystem::CreateLightBall(entt::registry& reg) {
	auto ball = Solar::Engine::GetECS().CreateGameObject(reg);
	auto& transComp = Solar::Engine::GetECS().AddComponent<Solar::Transform>(reg, ball);
	auto& colComp = Solar::Engine::GetECS().AddComponent<Solar::ColliderComponent>(reg, ball, worldId, ball);
	colComp.shapeDef.density = 0.5f;
	transComp.BindToB2Body(&colComp.bodyId);
	transComp.SetPosition(Solar::Engine::GetInputManager().GetMousePos());
	transComp.SetScale(float2(50.f, 50.f));
	colComp.SetCircleCollider(transComp.GetScale().x / 2);

	Solar::Engine::GetECS().AddComponent<Solar::RenderComponent>(reg, ball, "ball2");
}

void BallSpawnerSystem::CreateHeavyBall(entt::registry& reg) {
	auto ball = Solar::Engine::GetECS().CreateGameObject(reg);
	auto& transComp = Solar::Engine::GetECS().AddComponent<Solar::Transform>(reg, ball);
	auto& colComp = Solar::Engine::GetECS().AddComponent<Solar::ColliderComponent>(reg, ball, worldId, ball);
	colComp.shapeDef.density = 50.f;
	transComp.BindToB2Body(&colComp.bodyId);
	transComp.SetPosition(Solar::Engine::GetInputManager().GetMousePos());
	transComp.SetScale(float2(100.f, 100.f));
	colComp.SetCircleCollider(transComp.GetScale().x / 2);

	Solar::Engine::GetECS().AddComponent<Solar::RenderComponent>(reg, ball, "ball1");
}