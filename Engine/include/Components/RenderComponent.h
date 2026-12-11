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

		RenderComponent(Renderer& _renderer, std::string texFilePath) : renderer(_renderer) {
			SDL_Texture* tex = IMG_LoadTexture(renderer.renderer.get(), texFilePath.c_str());

			if (tex) {
				texture = std::unique_ptr<SDL_Texture, SDLTextureDeleter>(tex);
			}
			else {
				std::cout << "ERROR: Failed to load file " + texFilePath << std::endl;
			}
		};

		struct SDLTextureDeleter {
			void operator()(SDL_Texture* tex) { SDL_DestroyTexture(tex); };
		};

		std::unique_ptr<SDL_Texture, SDLTextureDeleter> texture;
		Renderer& renderer;


	};
}