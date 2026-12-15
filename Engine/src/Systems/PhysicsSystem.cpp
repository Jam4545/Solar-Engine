#include "Systems/PhysicsSystem.h"
#include "Components/TransformComponent.h"
#include "Components/ColliderComponent.h"

namespace Solar {
	void PhysicsSystem::Update(entt::registry& reg, TimeManager& time) {

		timeSinceLastStep += time.DeltaTime();

		if (timeSinceLastStep > fixedTimeStep) {
			timeSinceLastStep = 0;

			auto view = reg.view<Solar::Transform, ColliderComponent>();

			b2World_Step(worldId, fixedTimeStep, subStepCount);


			for (auto& entity : view) {
				auto& trans = view.get<Solar::Transform>(entity);
				auto& col = view.get<ColliderComponent>(entity);

				//if (!col.posInitialised) {
				//	b2Vec2 pos = { trans.GetPosition().x, trans.GetPosition().y};
				//	b2Rot rot;
				//	rot.s = trans.GetRotation().x;
				//	rot.c = trans.GetRotation().y;
				//	b2Body_SetTransform(col.bodyId, pos, rot);
				//	col.posInitialised = true;
				//}

				b2Pos _b2Pos = b2Body_GetPosition(col.bodyId);
				trans.SetPosition(float2(_b2Pos.x, _b2Pos.y));

				b2Rot _b2Rot = b2Body_GetRotation(col.bodyId);
				trans.SetRotation(float2(_b2Rot.c, _b2Rot.s));
			}
		}
	}
}