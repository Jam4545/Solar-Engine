#pragma once
#include "Components/Component.h"
#include <box2d/box2d.h>

namespace Solar {
	struct ColliderComponent : public Component {
		ColliderComponent(b2WorldId& worldId) {
			bodyDef = b2DefaultBodyDef();
			bodyDef.position = b2Pos_zero;
			bodyDef.type = b2_dynamicBody;
			bodyId = b2CreateBody(worldId, &bodyDef);
			colliderShape = b2MakeBox(50.f, 10.f);

			shapeDef = b2DefaultShapeDef();
			shapeDef.density = 1.f;
			shapeDef.material.friction = 0.3f;
			b2CreatePolygonShape(bodyId, &shapeDef, &colliderShape);
		};

		b2BodyDef bodyDef;
		b2BodyId bodyId;
		b2Polygon colliderShape;
		b2ShapeDef shapeDef;
	};
}