#include "Engine.h"
#include "Renderer.h"
#include "GameObject.h"
#include "Component.h"
#include "ObjectComponentSystem.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

#include <memory>
#include <vector>
#include <iostream>

namespace Solar {

	struct Engine::Impl {
		std::unique_ptr<Renderer> renderer;
		std::unique_ptr<ObjectComponentSystem> objectComponentSystem;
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

			Rect testRect = Rect(30, 30, 600, 300);
			impl->renderer->RenderSprite(testRect, Colour(1, 1, 1, 1), "Resources/cat.png");

			impl->renderer->EndFrame();
		};


		return 0;
	}
}