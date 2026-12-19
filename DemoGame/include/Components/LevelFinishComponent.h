#pragma once

#include "Solar.h"

struct LevelFinishComponent : public Solar::BaseComponent {
	bool hit = false;
	Solar::Key endKey = Solar::Key::BACKSPACE;
};