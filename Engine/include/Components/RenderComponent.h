#pragma once
#include <memory>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "Component.h"
#include "SolarTypes.h"
#include "ObjectComponentSystem.h"
#include "Renderer.h"

#include <iostream>

namespace Solar {

	struct RenderComponent : public Component {

		RenderComponent(std::shared_ptr<SDL_Texture> _tex) {
			tex = _tex;
		};

		std::shared_ptr<SDL_Texture> tex;
	};
}