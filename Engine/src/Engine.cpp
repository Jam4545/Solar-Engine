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

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlgpu3.h"

namespace Solar {

	struct Engine::Impl {
		std::shared_ptr<Renderer> renderer;
		std::unique_ptr<ObjectComponentSystem> objectComponentSystem;
	};


	Engine::Engine() = default;
	Engine::~Engine() = default;

	void Engine::Init()
	{
		impl = std::make_unique<Impl>();

		impl->renderer = std::make_shared<Renderer>();
		impl->renderer->Init();

		impl->objectComponentSystem = std::make_unique<ObjectComponentSystem>();
		impl->objectComponentSystem->Init();
	}

	int Engine::Run(BaseApplication& application)
	{
		application.Begin(*this);

		// Run the game
		while (true) {
			// Updates
			application.Update(*this);
			impl->objectComponentSystem->Update();

			// Rendering
			if(impl->renderer->BeginFrame()) break; // Call render, if it returns 1, SDL_EVENT_QUIT was called, so finish the game loop

			impl->objectComponentSystem->Update(); // Update all game objects (including render at the moment, might change later)

			ImGui::Begin("Hello");

			ImGui::Text("I am text");

			ImGui::End();

			impl->renderer->EndFrame();
		};



		return 0;
	}

	Renderer& Solar::Engine::GetRenderer()
	{
		return *impl->renderer.get();
	}
	ObjectComponentSystem& Solar::Engine::GetOCS()
	{
		return *impl->objectComponentSystem.get();
	}
}