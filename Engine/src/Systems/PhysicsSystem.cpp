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
			auto events = b2World_GetContactEvents(worldId);

			for (auto& entity : view) {
				// Update transform data
				auto& trans = view.get<Solar::Transform>(entity);
				auto& col = view.get<ColliderComponent>(entity);

				b2Pos _b2Pos = b2Body_GetPosition(col.bodyId);
				trans.translation = float2(_b2Pos.x, _b2Pos.y);

				b2Rot _b2Rot = b2Body_GetRotation(col.bodyId);
				trans.rotation = float2(_b2Rot.c, _b2Rot.s);

				// Clear collision data
				col.entitiesTouchedThisFrame.clear();
				col.entitiesLeftThisFrame.clear();
				
				// Add the entities that have begun touching
				for (int i = 0; i < events.beginCount; i++) {
					if (B2_ID_EQUALS(events.beginEvents[i].shapeIdA, col.shapeId)) {
						entt::entity* ent = (entt::entity*)b2Body_GetUserData(b2Shape_GetBody(events.beginEvents[i].shapeIdB));
						col.entitiesTouchedThisFrame.push_back(*ent);
						col.entitiesCurrentlyTouching.push_back(*ent);
					}
				}

				// Add and remove entities that no longer touch
				for (int i = 0; i < events.endCount; i++) {
					if (B2_ID_EQUALS(events.endEvents[i].shapeIdA, col.shapeId)) {
						entt::entity* ent = (entt::entity*)b2Body_GetUserData(b2Shape_GetBody(events.endEvents[i].shapeIdB));
						col.entitiesLeftThisFrame.push_back(*ent);
						for (int i = 0; i < col.entitiesCurrentlyTouching.size(); i++) {
							if (*ent == col.entitiesCurrentlyTouching[i]) {
								std::remove(col.entitiesCurrentlyTouching.begin(), col.entitiesCurrentlyTouching.end(), *ent);
							};
						}
					}
				} // This is way too many nests oh my god
			}
		}
	}
}