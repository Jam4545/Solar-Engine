#include "Systems/PhysicsSystem.h"
#include "Components/TransformComponent.h"
#include "Components/ColliderComponent.h"

namespace Solar {
	void PhysicsSystem::Update(entt::registry& reg, TimeManager& time) {

		timeSinceLastStep += time.DeltaTime();

		if (timeSinceLastStep > fixedTimeStep) {
			timeSinceLastStep -= fixedTimeStep;

			auto view = reg.view<Solar::Transform, ColliderComponent>();

			b2World_Step(worldId, fixedTimeStep * 10, subStepCount);


			for (auto& entity : view) {
				auto& trans = view.get<Solar::Transform>(entity);
				auto& col = view.get<ColliderComponent>(entity);

				b2Pos _b2Pos = b2Body_GetPosition(col.bodyId);
				trans.translation = float2(_b2Pos.x, _b2Pos.y);

				b2Rot _b2Rot = b2Body_GetRotation(col.bodyId);
				trans.rotation = float2(_b2Rot.c, _b2Rot.s);
			}
		}
	}
}