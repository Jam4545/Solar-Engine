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
		float2 translation = { 0.f,0.f };	// Location in pixels
		float2 scale = { 100.f, 100.f }; // Size in pixels
		float rotation = 0.f;

		Transform() = default;
	};
}

