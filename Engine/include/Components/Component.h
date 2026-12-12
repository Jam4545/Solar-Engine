#pragma once
#include <memory>
#include <string>

#include "SolarTypes.h"
#include "ObjectComponentSystem.h"


namespace entt {
	enum class entity : std::uint32_t;
}

namespace Solar {
	// BASE COMPONENT //
	class Component {
	public:
		Component() = default;
		~Component() = default;
	};
}