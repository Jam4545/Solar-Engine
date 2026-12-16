#pragma once

#include "Components/Component.h"

struct PlayerMovementComponent : public Solar::Component {
	float moveSpeed = 2.f;
	float jumpStrength = 2000.f;
};