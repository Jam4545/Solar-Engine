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
	class BaseComponent {
	public:
		BaseComponent() = default;
		~BaseComponent() = default;
	};
}