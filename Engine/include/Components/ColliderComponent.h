#pragma once
#include "Components/Component.h"
#include <box2d/box2d.h>

namespace Solar {
	struct ColliderComponent : public Component {
	public:
		ColliderComponent(b2WorldId& _worldId) : worldId(_worldId) {
			bodyDef = b2DefaultBodyDef();
			bodyDef.position = b2Pos_zero;
			bodyDef.type = b2_dynamicBody;
			bodyDef.motionLocks.angularZ = false;
			bodyId = b2CreateBody(worldId, &bodyDef);
			colliderShape = b2MakeBox(10.f, 10.f);

			shapeDef = b2DefaultShapeDef();
			shapeDef.density = 10.f;
			shapeDef.material.friction = 1.3f;
			shapeId = b2CreatePolygonShape(bodyId, &shapeDef, &colliderShape);
		};

		// Set box collider x and y size
		void SetBoxCollider(float2 size) {
			b2DestroyShape(shapeId, false);
			colliderShape = b2MakeBox(size.x / 2, size.y / 2);
			shapeId = b2CreatePolygonShape(bodyId, &shapeDef, &colliderShape);
		};
		
		// Set circle collider of radius
		void SetCircleCollider(float radius) {
			b2DestroyShape(shapeId, false);
			b2Circle circle;
			circle.center = { 0.f,0.f };
			circle.radius = radius;
			shapeId = b2CreateCircleShape(bodyId, &shapeDef, &circle);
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

		b2BodyId bodyId;
		b2ShapeDef shapeDef;

	private:
		b2BodyDef bodyDef;
		b2Polygon colliderShape;
		b2ShapeId shapeId;
		bool posInitialised = false;
		b2WorldId& worldId;

		friend class PhysicsSystem;
	};
}