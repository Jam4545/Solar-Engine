#pragma once

#include "Solar.h"

#include "Components/DeletionPlaneComponent.h"

class DeletionPlaneSystem : public Solar::BaseSystem {
	void Update(entt::registry& reg);
};