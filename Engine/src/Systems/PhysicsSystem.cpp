#include "Systems/PhysicsSystem.h"

namespace Solar {
	// System constructor
	PhysicsSystem::PhysicsSystem() {
		worldDef = b2DefaultWorldDef();
		worldDef.gravity = b2Vec2{ 0.0f, -9.8f };

		worldId = b2CreateWorld(&worldDef);
	};

	b2WorldId& PhysicsSystem::GetB2WorldId() {
		return worldId;
	}
}