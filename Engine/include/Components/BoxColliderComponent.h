#pragma once
#include <box2d/box2d.h>
#include "Components/ColliderComponent.h"

namespace Solar {
	struct BoxColliderComponent : public ColliderComponent {
		BoxColliderComponent(b2WorldId& worldId) : ColliderComponent(worldId) {

		};

	};
}