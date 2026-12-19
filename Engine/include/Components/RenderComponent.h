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

	struct RenderComponent : public BaseComponent {
		RenderComponent() {};
		RenderComponent(std::string _tex) : tex(_tex) {};
		RenderComponent(std::string _tex, int _renderLayer) : tex(_tex), renderLayer(_renderLayer) {};

		int renderLayer = 0;

		const static int minRenderLayer = 0;
		const static int maxRenderLayer = 10;

		bool flipHorizontal = false;
		bool flipVertical = false;

		bool show = true;

		std::string tex;
	};
}