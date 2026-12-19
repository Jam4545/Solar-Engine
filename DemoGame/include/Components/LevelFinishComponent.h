#pragma once

#include "Solar.h"

struct LevelFinishComponent : public Solar::Component {
	bool hit = false;
	Solar::Key endKey = Solar::Key::BACKSPACE;
};