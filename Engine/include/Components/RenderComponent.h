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
		private:
			std::string tex; //File path to texture
			Renderer& renderer;
		public:
			RenderComponent(Renderer& _renderer) :  renderer(_renderer) {};
	};
}