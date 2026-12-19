#include "Systems/PhysicsSystem.h"
#include "Components/TransformComponent.h"
#include "Components/ColliderComponent.h"

#include "Engine.h"

#include <iostream>

namespace Solar {
	void PhysicsSystem::Update(entt::registry& reg) {

		timeSinceLastStep += Engine::GetTimeManager().DeltaTime();

		if (timeSinceLastStep > fixedTimeStep) {
			timeSinceLastStep -= fixedTimeStep;

			

			b2World_Step(worldId, fixedTimeStep * 10, subStepCount);

			auto view = reg.view<Solar::Transform, ColliderComponent>();

			// Update transform data ///////////////////////////////////////////////////////////////////
			for (auto& entity : view) {
		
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

			// Contact events /////////////////////////////////////////////////////////////////////////
			b2ContactEvents contactEvents = b2World_GetContactEvents(worldId);
			b2ContactBeginTouchEvent* beginContactEvents = contactEvents.beginEvents;
			b2ContactEndTouchEvent* endContactEvents = contactEvents.endEvents;
			
			//std::cout << "Begun: " << contactEvents.beginCount << ", Ended: " << contactEvents.endCount << std::endl;

			for (int i = 0; i < contactEvents.beginCount; i++) {
				//std::cout << "Shape A: " << b2Shape_IsValid(endContactEvents[i].shapeIdA) << ", Shape B: " << b2Shape_IsValid(endContactEvents[i].shapeIdB) << std::endl;
				if (b2Shape_IsValid(beginContactEvents[i].shapeIdA) && b2Shape_IsValid(beginContactEvents[i].shapeIdB)) {
					b2BodyId id1 = b2Shape_GetBody(beginContactEvents[i].shapeIdA);
					entt::entity ent1 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id1));

					b2BodyId id2 = b2Shape_GetBody(beginContactEvents[i].shapeIdB);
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

			for (int i = 0; i < contactEvents.endCount; i++) {

				//std::cout << "Shape A: " << b2Shape_IsValid(endContactEvents[i].shapeIdA) << ", Shape B: " << b2Shape_IsValid(endContactEvents[i].shapeIdB) << std::endl;


				if (b2Shape_IsValid(endContactEvents[i].shapeIdA) && b2Shape_IsValid(endContactEvents[i].shapeIdB)) {

					b2BodyId id1 = b2Shape_GetBody(endContactEvents[i].shapeIdA);
					entt::entity ent1 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id1));

					b2BodyId id2 = b2Shape_GetBody(endContactEvents[i].shapeIdB);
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

			// Sensor events //////////////////////////////////////////////////////////

			b2SensorEvents sensorEvents = b2World_GetSensorEvents(worldId);
			b2SensorBeginTouchEvent* beginSensorEvents = sensorEvents.beginEvents;
			b2SensorEndTouchEvent* endSensorEvents = sensorEvents.endEvents;

			//std::cout << "Begun: " << sensorEvents.beginCount << ", Ended: " << sensorEvents.endCount << std::endl;

			for (int i = 0; i < sensorEvents.beginCount; i++) {
				//std::cout << "Shape A: " << b2Shape_IsValid(endSensorEvents[i].sensorShapeId) << ", Shape B: " << b2Shape_IsValid(endSensorEvents[i].visitorShapeId) << std::endl;
				if (b2Shape_IsValid(beginSensorEvents[i].sensorShapeId) && b2Shape_IsValid(beginSensorEvents[i].visitorShapeId)) {
					b2BodyId id1 = b2Shape_GetBody(beginSensorEvents[i].sensorShapeId);
					entt::entity ent1 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id1));

					b2BodyId id2 = b2Shape_GetBody(beginSensorEvents[i].visitorShapeId);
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

			for (int i = 0; i < sensorEvents.endCount; i++) {

				//std::cout << "Shape A: " << b2Shape_IsValid(endSensorEvents[i].sensorShapeId) << ", Shape B: " << b2Shape_IsValid(endSensorEvents[i].visitorShapeId) << std::endl;


				if (b2Shape_IsValid(endSensorEvents[i].sensorShapeId) && b2Shape_IsValid(endSensorEvents[i].visitorShapeId)) {

					b2BodyId id1 = b2Shape_GetBody(endSensorEvents[i].sensorShapeId);
					entt::entity ent1 = (entt::entity)(uintptr_t)(b2Body_GetUserData(id1));

					b2BodyId id2 = b2Shape_GetBody(endSensorEvents[i].visitorShapeId);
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