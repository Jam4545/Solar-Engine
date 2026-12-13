#pragma once
#include <box2d/box2d.h>
#include "Components/ColliderComponent.h"

namespace Solar {
	class BoxColliderComponent : public BaseColliderComponent {
		
		bool inheritRectFromTransform = false; // If true, shape will be set based on transform component each frame
	};
}