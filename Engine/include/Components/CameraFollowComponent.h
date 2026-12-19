#pragma once

#include "Components/Component.h"

namespace Solar {
	struct CameraFollowComponent : public Solar::BaseComponent {
		CameraFollowComponent(bool _isCurrentTarget) : isCurrentTarget(_isCurrentTarget) {};
		bool isCurrentTarget;
	};
};