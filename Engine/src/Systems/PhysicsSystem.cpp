#include "Systems/PhysicsSystem.h"
#include "Components/TransformComponent.h"
#include "Components/ColliderComponent.h"

#include <iostream>

namespace Solar {
	void PhysicsSystem::Update(entt::registry& reg, TimeManager& time) {

		timeSinceLastStep += time.DeltaTime();

		if (timeSinceLastStep > fixedTimeStep) {
			timeSinceLastStep -= fixedTimeStep;

			

			b2World_Step(worldId, fixedTimeStep * 10, subStepCount);

			auto view = reg.view<Solar::Transform, ColliderComponent>();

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
				//// Add the entities that have begun touching
				//for (int i = 0; i < events.beginCount; i++) {
				//	if (B2_ID_EQUALS(events.beginEvents[i].shapeIdA, col.shapeId)) {
				//		entt::entity* ent = (entt::entity*)b2Body_GetUserData(b2Shape_GetBody(events.beginEvents[i].shapeIdB));
				//		col.entitiesTouchedThisFrame.push_back(*ent);
				//		col.entitiesCurrentlyTouching.push_back(*ent);
				//	}
				//}

				//// Add and remove entities that no longer touch
				//for (int i = 0; i < events.endCount; i++) {
				//	if (B2_ID_EQUALS(events.endEvents[i].shapeIdA, col.shapeId)) {
				//		entt::entity* ent = (entt::entity*)b2Body_GetUserData(b2Shape_GetBody(events.endEvents[i].shapeIdB));
				//		col.entitiesLeftThisFrame.push_back(*ent);
				//		for (int i = 0; i < col.entitiesCurrentlyTouching.size(); i++) {
				//			if (*ent == col.entitiesCurrentlyTouching[i]) {
				//				std::remove(col.entitiesCurrentlyTouching.begin(), col.entitiesCurrentlyTouching.end(), *ent);
				//			};
				//		}
				//	}
				//} 
			}

			b2ContactEvents events = b2World_GetContactEvents(worldId);
			b2ContactBeginTouchEvent* beginEvents = b2World_GetContactEvents(worldId).beginEvents;
			b2ContactEndTouchEvent* endEvents = b2World_GetContactEvents(worldId).endEvents;

			for (int i = 0; i < events.beginCount; i++) {
				if (b2Shape_IsValid(beginEvents[i].shapeIdA) && b2Shape_IsValid(beginEvents[i].shapeIdB)) {
					b2BodyId id1 = b2Shape_GetBody(beginEvents[i].shapeIdA);
					entt::entity ent1 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id1));

					b2BodyId id2 = b2Shape_GetBody(beginEvents[i].shapeIdB);
					entt::entity ent2 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id2));

					if (reg.valid(ent1) && reg.valid(ent2)) {
						if (reg.any_of<ColliderComponent>(ent1) && reg.any_of<ColliderComponent>(ent2)) {
							auto& col1 = view.get<ColliderComponent>(ent1);
							auto& col2 = view.get<ColliderComponent>(ent2);

							col1.entitiesTouchedThisFrame.push_back(ent2);
							col2.entitiesTouchedThisFrame.push_back(ent1);

							col1.entitiesCurrentlyTouching.push_back(ent2);
							col2.entitiesCurrentlyTouching.push_back(ent1);
						}
					}
				}
			}

			for (int i = 0; i < events.endCount; i++) {
				if (b2Shape_IsValid(endEvents[i].shapeIdA) && b2Shape_IsValid(endEvents[i].shapeIdB)) {
					b2BodyId id1 = b2Shape_GetBody(endEvents[i].shapeIdA);
					entt::entity ent1 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id1));

					b2BodyId id2 = b2Shape_GetBody(endEvents[i].shapeIdB);
					entt::entity ent2 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id2));

					if (reg.valid(ent1) && reg.valid(ent2)) {
						if (reg.any_of<ColliderComponent>(ent1) && reg.any_of<ColliderComponent>(ent2)) {
							auto& col1 = view.get<ColliderComponent>(ent1);
							auto& col2 = view.get<ColliderComponent>(ent2);

							col1.entitiesLeftThisFrame.push_back(ent2);
							col2.entitiesLeftThisFrame.push_back(ent1);

							for (int i = 0; i < col2.entitiesCurrentlyTouching.size(); i++) {
								if (ent1 == col2.entitiesCurrentlyTouching[i]) {
									col2.entitiesCurrentlyTouching.erase(col2.entitiesCurrentlyTouching.begin() + i);
								};
							}

							for (int i = 0; i < col1.entitiesCurrentlyTouching.size(); i++) {
								if (ent2 == col1.entitiesCurrentlyTouching[i]) {
									col1.entitiesCurrentlyTouching.erase(col1.entitiesCurrentlyTouching.begin() + i);
								};
							}
						}
					}
				};
			}
		}
	}
}