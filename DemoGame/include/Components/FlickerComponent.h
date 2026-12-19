#pragma once
#include "Solar.h"

struct FlickerComponent : public Solar::BaseComponent {
	float changeRate = 1.f; // Time between changes in seconds
	float currentTime = 0.f;
};