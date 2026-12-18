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
			}

			b2ContactEvents events = b2World_GetContactEvents(worldId);
			b2ContactBeginTouchEvent* beginEvents = events.beginEvents;
			b2ContactEndTouchEvent* endEvents = events.endEvents;

			std::cout << "Begun: " << events.beginCount << ", Ended: " << events.endCount << std::endl;

			for (int i = 0; i < events.beginCount; i++) {
				std::cout << "Shape A: " << b2Shape_IsValid(endEvents[i].shapeIdA) << ", Shape B: " << b2Shape_IsValid(endEvents[i].shapeIdB) << std::endl;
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



			for (auto& ent : view) {
				auto& col = view.get<ColliderComponent>(ent);
			}

			for (int i = 0; i < events.endCount; i++) {

				std::cout << "Shape A: " << b2Shape_IsValid(endEvents[i].shapeIdA) << ", Shape B: " << b2Shape_IsValid(endEvents[i].shapeIdB) << std::endl;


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

							for (int i = 0; i < col2.entitiesCurrentlyTouching.size();) {
								if (ent1 == col2.entitiesCurrentlyTouching[i]) {
									col2.entitiesCurrentlyTouching.erase(col2.entitiesCurrentlyTouching.begin() + i);
								}
								else i++;
							}

							for (int i = 0; i < col1.entitiesCurrentlyTouching.size();) {
								if (ent2 == col1.entitiesCurrentlyTouching[i]) {
									col1.entitiesCurrentlyTouching.erase(col1.entitiesCurrentlyTouching.begin() + i);
								}
								else i++;
							}
						}
					}
				};
			}
		}
	}
}