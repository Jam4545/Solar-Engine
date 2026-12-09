#pragma once
#include <memory>
#include <string>

#include "Component.h"
#include "SolarTypes.h"
#include "ObjectComponentSystem.h"
#include "Renderer.h"

namespace Solar {


	// RENDER COMPONENT //
	struct RenderComponent : public Component {
			RenderComponent(Renderer& _renderer);

			std::string tex; //File path to texture
			Renderer& renderer;
	};
}