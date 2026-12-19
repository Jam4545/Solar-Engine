#pragma once

#include "Solar.h"

struct DeletionPlaneComponent : public Solar::BaseComponent {
	// When y position < this, object will be deleted
	float deleteHeight = 2000.f;
};