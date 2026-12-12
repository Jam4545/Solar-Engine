#pragma once
#include <memory>
#include <string>

#include "Component.h"
#include "SolarTypes.h"
#include "ObjectComponentSystem.h"


// TRANSFORM COMPONENT //
namespace Solar {
	struct Transform : public Component {
	public:
		float2 translation = { 0.f,0.f };	// Local location in pixels
		float2 scale = { 100.f, 100.f }; // Local size in pixels
		float rotation = 0.f; // Local rotation in degrees 0->360

		Transform() = default;
	};
}

