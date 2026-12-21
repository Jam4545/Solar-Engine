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
	Engine::Engine() = default;
	Engine::~Engine() = default;

	void Engine::Init()
	{
		std::cout << "Initialising Solar Engine... \n";

		renderer = std::make_shared<Renderer>();
		renderer->Init();

		objectComponentSystem = std::make_unique<ObjectComponentSystem>();
		objectComponentSystem->Init();

		inputManager = std::make_unique<InputManager>();
		inputManager->Init();

		timeManager = std::make_unique<TimeManager>();

		resourceManager = std::make_unique<ResourceManager>(renderer->GetSDLRenderer());

		sceneManager = std::make_unique<SceneManager>();
		
		std::cout << "Solar Engine initialised\n\n";
	}

	int Engine::Run(BaseApplication& application)
	{
		// Give scenemanager a reference to application and engine (this feels icky and I don't like it but it works)
		sceneManager->application = &application;

		// Begin the application
		application.Begin();

		// Run the game
		while (!application.IsEnded()) {
			// Update time
			timeManager->Update();
			

			inputManager->UpdateFixed();

			SDL_Event event;
			bool test = true;
			while (SDL_PollEvent(&event)) {
				ImGui_ImplSDL3_ProcessEvent(&event);
				inputManager->UpdateEvents(&event);
				if (event.type == SDL_EVENT_QUIT) {

					std::cout << "SDL EVENT QUIT\n";
					return 1;
				}
			}

			if(!sceneManager->switchingScene) application.HandleInput();

			// Update
			if (!sceneManager->switchingScene) application.Update();

			// Rendering
			if (!sceneManager->switchingScene) {
				if (renderer->BeginFrame()) break; // Call render, if it returns 1, SDL_EVENT_QUIT was called, so finish the game loop

				// Base render
				application.Render();

				// ImGui render
				application.ImGuiRender();

				renderer->EndFrame();
			}

			if (sceneManager->switchingScene) {
				// End the current scene
				if (application.currentScene) {
					application.currentScene->End();
					application.currentScene.reset();
				}

				std::cout << "\nSwitching to new scene: " << typeid(*sceneManager->sceneToSwitchTo.get()).name() << "\n\n";
				application.currentScene = std::move(sceneManager->sceneToSwitchTo);
				application.currentScene->Begin();
				renderer->SetCameraPos({ 0, 0 });

				sceneManager->switchingScene = false;
			};
		};

		End(application);
		return 0;
	}

	void Engine::End(BaseApplication& application) {
		std::cout << "Closing Engine... ";
		renderer.reset();
		objectComponentSystem.reset();
		timeManager.reset();
		inputManager.reset();
		resourceManager.reset();
		sceneManager.reset();
		std::cout << "Done\n";
	}

	Renderer& Solar::Engine::GetRenderer()
	{
		return *renderer.get();
	}

	ObjectComponentSystem& Solar::Engine::GetECS()
	{
		return *objectComponentSystem.get();
	}

	InputManager& Solar::Engine::GetInputManager()
	{
		return *inputManager.get();
	}

	TimeManager& Solar::Engine::GetTimeManager()
	{
		return *timeManager.get();
	}

	ResourceManager& Solar::Engine::GetResourceManager()
	{
		return *resourceManager.get();
	}

	SceneManager& Solar::Engine::GetSceneManager() {
		return *sceneManager.get();
	}
}