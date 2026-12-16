#include "Engine.h"
#include "Renderer.h"
#include "ObjectComponentSystem.h"
#include "BaseApplication.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <box2d/box2d.h>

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
		std::unique_ptr<InputManager> inputManager;
		std::unique_ptr<TimeManager> timeManager;
		std::unique_ptr<ResourceManager> resourceManager;
		std::unique_ptr<SceneManager> sceneManager;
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

		impl->inputManager = std::make_unique<InputManager>();
		impl->inputManager->Init();

		impl->timeManager = std::make_unique<TimeManager>();

		impl->resourceManager = std::make_unique<ResourceManager>(impl->renderer->GetSDLRenderer());

		impl->sceneManager = std::make_unique<SceneManager>();
	}

	int Engine::Run(BaseApplication& application)
	{
		// Give scenemanager a reference to application and engine (this feels icky and I don't like it but it works)
		impl->sceneManager->application = &application;
		impl->sceneManager->engine = this;

		// Begin the application
		application.Begin(*this);

		// Run the game
		while (!application.IsEnded()) {
			// Update time
			impl->timeManager->Update();
			

			impl->inputManager->UpdateFixed();

			SDL_Event event;
			bool test = true;
			while (SDL_PollEvent(&event)) {
				ImGui_ImplSDL3_ProcessEvent(&event);
				impl->inputManager->UpdateEvents(&event);
				if (event.type == SDL_EVENT_QUIT) {

					std::cout << "SDL EVENT QUIT\n";
					return 1;
				}
			}

			application.HandleInput(*this, *impl->timeManager.get());

			// Update
			application.Update(*this, *impl->timeManager.get());

			// Rendering
			if(impl->renderer->BeginFrame()) break; // Call render, if it returns 1, SDL_EVENT_QUIT was called, so finish the game loop

			// Base render
			application.Render(*this, *impl->timeManager.get());

			// ImGui render
			application.ImGuiRender(*this, *impl->timeManager.get());



			impl->renderer->EndFrame();
		};

		End(application);
		return 0;
	}

	void Engine::End(BaseApplication& application) {
		impl->renderer.reset();
		impl->objectComponentSystem.reset();
		impl->timeManager.reset();
		impl->inputManager.reset();
		impl->resourceManager.reset();
		impl->sceneManager.reset();
		impl.reset();
	}

	Renderer& Solar::Engine::GetRenderer()
	{
		return *impl->renderer.get();
	}

	ObjectComponentSystem& Solar::Engine::GetECS()
	{
		return *impl->objectComponentSystem.get();
	}

	InputManager& Solar::Engine::GetInputManager()
	{
		return *impl->inputManager.get();
	}

	TimeManager& Solar::Engine::GetTimeManager()
	{
		return *impl->timeManager.get();
	}

	ResourceManager& Solar::Engine::GetResourceManager()
	{
		return *impl->resourceManager.get();
	}

	SceneManager& Solar::Engine::GetSceneManager() {
		return *impl->sceneManager.get();
	}
}