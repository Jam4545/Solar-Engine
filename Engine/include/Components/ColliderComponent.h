#pragma once
#include "Components/Component.h"
#include "TagComponent.h"
#include <box2d/box2d.h>

namespace Solar {
	// To construct this in AddCompontent, the four params should be: registry, entt::entity, worldId, entt::entity
	struct ColliderComponent : public Component {
	public:
		ColliderComponent(b2WorldId& _worldId, entt::entity ent) : worldId(_worldId) {
			bodyDef = b2DefaultBodyDef();
			bodyDef.position = b2Pos_zero;
			bodyDef.type = b2_dynamicBody;
			bodyDef.userData = (void*)ent;
			bodyDef.motionLocks.angularZ = false;
			bodyId = b2CreateBody(worldId, &bodyDef);
			//b2Body_SetUserData(bodyId, ent); // Set the user data to the entt::entity

			shapeDef = b2DefaultShapeDef();
			shapeDef.density = 10.f;
			shapeDef.material.friction = 1.3f;
			shapeDef.enableContactEvents = true;
			shapeDef.enableSensorEvents = true;
		};

		// Set box collider x and y size
		void SetBoxCollider(float2 size) {
			if(b2Shape_IsValid(shapeId)) b2DestroyShape(shapeId, false);
			colliderShape = b2MakeBox(size.x / 2, size.y / 2);
			shapeId = b2CreatePolygonShape(bodyId, &shapeDef, &colliderShape);
			//std::cout << "Hello!";
		};
		
		// Set circle collider of radius
		void SetCircleCollider(float radius) {
			if (b2Shape_IsValid(shapeId)) b2DestroyShape(shapeId, false);
			b2Circle circle;
			circle.center = { 0.f,0.f };
			circle.radius = radius;
			shapeId = b2CreateCircleShape(bodyId, &shapeDef, &circle);
			//std::cout << "Hello!";
		}

		// Set body type to dynamic, static or kinematic
		void SetBodyType(b2BodyType type) {
			b2Body_SetType(bodyId, type);
		};

		// If true, object will not rotate 
		void SetLockRotation(bool lock) {

			bodyDef.motionLocks.angularZ = lock;
			bodyId = b2CreateBody(worldId, &bodyDef);
		}

		// If true, object will not physically stop other rigid bodies, collider will have to be remade for this to take effect
		void SetIsSensor(bool _tf) { 
			shapeDef.isSensor = _tf;
		};

		bool IsTouching(entt::entity ent) {
			for (int i = 0; i < entitiesCurrentlyTouching.size(); i++) {
				if (entitiesCurrentlyTouching[i] == ent) {
					return true;
				}
			}
			return false;
		}

		bool IsTouchingEntityWithTag(entt::registry& reg, std::string tag) {
			auto view = reg.view<TagComponent>();
			for (auto& ent : view) {
				if (view.get<TagComponent>(ent).tag == tag) {	
					for (int i = 0; i < entitiesCurrentlyTouching.size(); i++) {
						if (ent == entitiesCurrentlyTouching[i]) return true;
					}
				}
			}
			return false;
		}

		b2BodyId bodyId;
		b2ShapeDef shapeDef;

		std::vector<entt::entity> entitiesTouchedThisFrame; // Vector of entites that have begun colliding with this object this frame, all of these entities are also contained in entitiesCurrentlyTouching
		std::vector<entt::entity> entitiesCurrentlyTouching; // Vector of entities currently colliding with this object
		std::vector<entt::entity> entitiesLeftThisFrame; // Vector of entities that stopped colliding with this object this frame
		//std::vector<entt::entity> entitiesHitThisFrame;

	private:
		b2BodyDef bodyDef;
		b2Polygon colliderShape;
		b2ShapeId shapeId;
		bool posInitialised = false;
		b2WorldId& worldId;

		friend class PhysicsSystem;
	};
}