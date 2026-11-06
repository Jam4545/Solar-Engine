#include "Renderer.h"

#include <SDL3/SDL.h>

#include <iostream>
#include <string>

namespace Solar {

	struct SDLWindowDeleter {
		void operator()(SDL_Window* window) { SDL_DestroyWindow(window); };
	};
	struct SDLRendererDeleter {
		void operator()(SDL_Renderer* renderer) { SDL_DestroyRenderer(renderer); };
	};

	struct Renderer::Impl {
		std::unique_ptr<SDL_Window, SDLWindowDeleter> window;
		std::unique_ptr<SDL_Renderer, SDLRendererDeleter> renderer;

		int winSizeX = 800;
		int winSizeY = 600;
	};

	Renderer::Renderer() = default;
	Renderer::~Renderer() = default;

	void Renderer::Init() {
		// Init impl
		impl = std::make_unique<Impl>();
		impl->window.reset(SDL_CreateWindow("Solar Engine", impl->winSizeX, impl->winSizeY, SDL_WINDOW_RESIZABLE));
		impl->renderer.reset(SDL_CreateRenderer(impl->window.get(), nullptr));

		// Init SDL
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			std::cout << "SDL initialisation failed\n";
		};
	}

	int Renderer::Render()
	{
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				std::cout << "SDL EVENT QUIT\n";
				return 1;
			}
		}

		SDL_SetRenderDrawColor(impl->renderer.get(), 255, 223, 186, 255);
		SDL_RenderClear(impl->renderer.get());
		SDL_RenderPresent(impl->renderer.get());

		return 0;
	}
}