#pragma once

#include "Solar.h"

struct LevelFinishComponent : public Solar::Component {
	bool hit = false;
};