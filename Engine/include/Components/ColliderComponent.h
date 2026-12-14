#pragma once
#include "Components/Component.h"
#include <box2d/box2d.h>

namespace Solar {
	class ColliderComponent : public Component {
		ColliderComponent(b2WorldId& worldId) {
			bodyDef = b2DefaultBodyDef();
			bodyId = b2CreateBody(worldId, &bodyDef);

		};
		b2BodyDef bodyDef;
		b2BodyId bodyId;
		b2Polygon collider;
	};
}