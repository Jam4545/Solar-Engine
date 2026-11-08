#include "Engine.h"
#include "Renderer.h"

#include <SDL3/SDL.h>

#include <memory>
#include <iostream>

namespace Solar {

	struct Engine::Impl {
		std::unique_ptr<Renderer> renderer;
	};


	Engine::Engine() = default;
	Engine::~Engine() = default;

	void Engine::Init()
	{
		impl = std::make_unique<Impl>();
		impl->renderer = std::make_unique<Renderer>();
		impl->renderer->Init();
	}

	int Engine::Run(BaseApplication& application)
	{
		while (true) {
			if(impl->renderer->BeginFrame()) break; // Call render, if it returns 1, SDL_EVENT_QUIT was called, so finish the game loop

			Rect testRect = Rect(10, 10, 50, 50);

			impl->renderer->RenderSprite(testRect, Colour(0, 0, 255, 255));

			impl->renderer->EndFrame();
		};


		return 0;
	}
}