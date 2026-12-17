#pragma once

#include "Components/Component.h"

namespace Solar {
	struct TagComponent : public Component {
		TagComponent(std::string _tag) : tag(_tag) {};
		std::string tag;
	};
};