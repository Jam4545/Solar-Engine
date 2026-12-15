#pragma once
#include "Components/Component.h"
#include <box2d/box2d.h>

namespace Solar {
	struct ColliderComponent : public Component {
	public:
		ColliderComponent(b2WorldId& _worldId) : worldId(_worldId) {
			bodyDef = b2DefaultBodyDef();
			bodyDef.position = b2Pos_zero;
			//bodyDef.type = b2_dynamicBody;
			bodyId = b2CreateBody(worldId, &bodyDef);
			colliderShape = b2MakeBox(10.f, 10.f);

			shapeDef = b2DefaultShapeDef();
			shapeDef.density = 1.f;
			shapeDef.material.friction = 0.3f;
			b2CreatePolygonShape(bodyId, &shapeDef, &colliderShape);
		};

		void SetBoxCollider(float2 size) { // Set box collider x and y size
			colliderShape = b2MakeBox(size.y / 2, size.x / 2);
			RemakeBody();
		};
		
		void SetBodyType(b2BodyType type) {
			bodyDef.type = type;
			RemakeBody();
		};

		b2BodyId bodyId;
	private:
		b2BodyDef bodyDef;
		b2Polygon colliderShape;
		b2ShapeDef shapeDef;
		bool posInitialised = false;
		b2WorldId& worldId;

		friend class PhysicsSystem;

		void RemakeBody() {
			bodyDef.position = b2Body_GetPosition(bodyId);
			bodyDef.rotation = b2Body_GetRotation(bodyId);

			bodyId = b2CreateBody(worldId, &bodyDef);
			b2CreatePolygonShape(bodyId, &shapeDef, &colliderShape);
			posInitialised = false;
		}
	};
}