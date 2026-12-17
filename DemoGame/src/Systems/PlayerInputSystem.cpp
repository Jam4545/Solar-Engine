#include "Systems/PlayerInputSystem.h"

#include "Components/PlayerInputComponent.h"
#include "Components/PlayerMovementComponent.h"

void PlayerInputSystem::HandleInput(entt::registry& reg, Solar::TimeManager& time)
{
	auto view = reg.view<Solar::Transform, PlayerInputComponent, PlayerMovementComponent,Solar::ColliderComponent>();

	for (auto& entity : view) {
		auto& transComp = reg.get<Solar::Transform>(entity);
		auto& inputComp = reg.get<PlayerInputComponent>(entity);
		auto& colComp = reg.get<Solar::ColliderComponent>(entity);
		auto& moveComp = reg.get<PlayerMovementComponent>(entity);

		if (input.IsKeyDown(inputComp.leftKey)) {
			//transComp.Move(float2(-50.f,0.f) * time.DeltaTime());
			b2Body_SetLinearVelocity(colComp.bodyId, b2Vec2(-1 * moveComp.moveSpeed, b2Body_GetLinearVelocity(colComp.bodyId).y));
		}
		if (input.IsKeyReleased(inputComp.leftKey)) {
			//transComp.Move(float2(-50.f,0.f) * time.DeltaTime());
			b2Body_SetLinearVelocity(colComp.bodyId, b2Vec2(0, b2Body_GetLinearVelocity(colComp.bodyId).y));
		}
		if (input.IsKeyDown(inputComp.rightKey)) {
			//transComp.Move(float2(50.f,0.f) * time.DeltaTime());
			b2Body_SetLinearVelocity(colComp.bodyId, b2Vec2(1 * moveComp.moveSpeed, b2Body_GetLinearVelocity(colComp.bodyId).y));
		}
		if (input.IsKeyReleased(inputComp.rightKey)) {
			//transComp.Move(float2(-50.f,0.f) * time.DeltaTime());
			b2Body_SetLinearVelocity(colComp.bodyId, b2Vec2(0, b2Body_GetLinearVelocity(colComp.bodyId).y));
		}
		if (input.IsKeyPressed(inputComp.jumpKey)) {
			//b2Body_ApplyForceToCenter(colComp.bodyId, b2Vec2(0, -1) * moveComp.jumpStrength, true);
			b2Body_SetLinearVelocity(colComp.bodyId, b2Vec2(b2Body_GetLinearVelocity(colComp.bodyId).x, -1 * moveComp.jumpStrength));
		}
	}
}
