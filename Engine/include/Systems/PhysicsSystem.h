#pragma once

#include "Systems/System.h"

#include <box2d/box2d.h>

namespace Solar {
	class PhysicsSystem : public BaseSystem {
	public:
		PhysicsSystem();

		b2WorldId& GetB2WorldId();

	private:
		b2WorldDef worldDef;
		b2WorldId worldId;

		friend class Engine;
	};
}