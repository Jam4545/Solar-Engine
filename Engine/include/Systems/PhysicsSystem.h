#pragma once

#include "Systems/System.h"

#include <box2d/box2d.h>

namespace Solar {
	class PhysicsSystem : public BaseSystem {
	public:
		b2WorldDef worldDef = b2DefaultWorldDef();
	};
}