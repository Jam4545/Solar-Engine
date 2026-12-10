#pragma once
#include <memory>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include "Component.h"
#include "SolarTypes.h"
#include "ObjectComponentSystem.h"
#include "Renderer.h"

namespace Solar {


	// RENDER COMPONENT //
	struct RenderComponent : public Component {
		RenderComponent(Renderer& _renderer, std::string texFilePath);

		std::unique_ptr<SDL_Texture> texture;
		Renderer& renderer;
	};
}