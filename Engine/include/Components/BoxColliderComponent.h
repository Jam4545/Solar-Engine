#pragma once

#include "Component.h"
#include "SolarTypes.h"

namespace Solar {
	class BoxColliderComponent : public Component {
		Rect shape;
		bool inheritRectFromTransform = false; // If true, shape will be set based on transform component each frame
	};
}