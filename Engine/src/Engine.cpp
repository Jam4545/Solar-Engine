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
			if(impl->renderer->Render()) break; // Call render, if it returns 1, SDL_EVENT_QUIT was called, so finish the game loop
		};

		return 0;
	}
}