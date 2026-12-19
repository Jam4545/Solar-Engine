#pragma once

#include "Components/Component.h"

struct PlayerMovementComponent : public Solar::BaseComponent {
	float moveSpeed = 20.f;
	float jumpStrength = 75.f;
};