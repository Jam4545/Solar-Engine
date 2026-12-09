#include "Renderer.h"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>

#include <SDL3_image/SDL_image.h>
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
		// Init SDL
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			std::cout << "SDL initialisation failed\n";
		};

		// Init impl
		impl = std::make_unique<Impl>();
		impl->window.reset(SDL_CreateWindow("Solar Engine", impl->winSizeX, impl->winSizeY, SDL_WINDOW_RESIZABLE));
		impl->renderer.reset(SDL_CreateRenderer(impl->window.get(), nullptr));

		// Setup Dear ImGui context
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();

		// Setup Platform/Renderer backends
		ImGui_ImplSDL3_InitForSDLRenderer(impl->window.get(), impl->renderer.get());
		ImGui_ImplSDLRenderer3_Init(impl->renderer.get());
	}

	int Renderer::BeginFrame()
	{
		
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			ImGui_ImplSDL3_ProcessEvent(&event);
			if (event.type == SDL_EVENT_QUIT) {
				std::cout << "SDL EVENT QUIT\n";
				return 1;
			}
		}

		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

		ImGui_ImplSDLRenderer3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();
		SDL_SetRenderDrawColor(impl->renderer.get(), 255, 223, 186, 255);
		SDL_RenderClear(impl->renderer.get());


		return 0;
	}

	int Renderer::RenderSprite(Rect rect, Colour col, const char* texFilePath)
	{
		SDL_Texture* texture = IMG_LoadTexture(impl->renderer.get(), texFilePath);

		SDL_Vertex vertices[4] = {
			{{rect.x, rect.y}, {col.r, col.g, col.b, col.a}, {0.f,0.f}}, // Top-left
			{{rect.x + rect.width, rect.y}, {col.r, col.g, col.b, col.a}, {1.f,0.f}}, // Top-right
			{{rect.x + rect.width, rect.y + rect.height}, {col.r, col.g, col.b, col.a}, {1.f,1.f}}, // Bottom-right
			{{rect.x, rect.y + rect.height}, {col.r, col.g, col.b, col.a}, {0.f,1.f}}, // Bottom-left
		};
		int indices[] = { 0,1,2,0,2,3 };

		SDL_RenderGeometry(impl->renderer.get(), texture, vertices, 4, indices, 6);

		return 0;
	}

	int Renderer::Update() {

		return 0;
	}

	int Renderer::EndFrame()
	{

		ImGui::Render();

		ImGuiIO& io = ImGui::GetIO();
		SDL_SetRenderScale(impl->renderer.get(), io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);

		ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), impl->renderer.get());
		SDL_RenderPresent(impl->renderer.get());

		return 0;
	}
}