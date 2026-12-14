#include "Systems/PhysicsSystem.h"
#include "Components/TransformComponent.h"
#include "Components/ColliderComponent.h"

namespace Solar {
	void PhysicsSystem::Update(entt::registry& reg, TimeManager& time) {
		
		auto view = reg.view<Solar::Transform, ColliderComponent>();

		b2World_Step(worldId, timeStep, subStepCount);


		for (auto& entity : view) {
			auto& trans = view.get<Solar::Transform>(entity);
			auto& col = view.get<ColliderComponent>(entity);

			if (!col.posInitialised) {
				b2Vec2 pos = { trans.translation.x, trans.translation.y };
				b2Rot rot;
				rot.s = sin(trans.rotation);
				rot.c = cos(trans.rotation);
				b2Body_SetTransform(col.bodyId, pos, rot);
				col.posInitialised = true;
			}

			auto b2Pos = b2Body_GetPosition(col.bodyId);
			trans.translation.x = b2Pos.x;
			trans.translation.y = b2Pos.y;
		}
	}
}