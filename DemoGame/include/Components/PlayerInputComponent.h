#pragma once

#include "Solar.h"

struct PlayerInputComponent : public Solar::Component {
	Solar::Key leftKey = Solar::Key::A;
	Solar::Key rightKey = Solar::Key::D;
	Solar::Key jumpKey = Solar::Key::SPACE;
};