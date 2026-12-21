#include "Renderer.h"
#include "Renderer.h"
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
	Renderer::Renderer() = default;
	Renderer::~Renderer() = default;

	void Renderer::Init() {

		std::cout << "Initialising renderer... ";

		// Init SDL
		if (!SDL_Init(SDL_INIT_VIDEO)) {
			std::cout << "SDL initialisation failed\n";
		};

		// Init impl

		window.reset(SDL_CreateWindow("Solar Engine", winSizeX, winSizeY, SDL_WINDOW_RESIZABLE));
		renderer.reset(SDL_CreateRenderer(window.get(), nullptr));

		// Setup Dear ImGui context
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();

		ImGuiIO& io = ImGui::GetIO(); 
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

		// Setup Platform/Renderer backends
		ImGui_ImplSDL3_InitForSDLRenderer(window.get(), renderer.get());
		ImGui_ImplSDLRenderer3_Init(renderer.get());

		// Set camera default position
		cameraPos = { 0,0 };

		std::cout << "Done\n";
	}

	int Renderer::BeginFrame()
	{

		ImGui_ImplSDLRenderer3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();

		SDL_SetRenderDrawColor(renderer.get(), backgroundCol.x, backgroundCol.y, backgroundCol.z, backgroundCol.w);
		SDL_RenderClear(renderer.get());


		return 0;
	}

	int Renderer::RenderSprite(Rect rect, float angle, SDL_Texture& tex)
	{
		return RenderSprite(rect, angle, tex, false, false);
	}

	int Renderer::RenderSprite(Rect rect, float angle, SDL_Texture& tex, bool flipHorizontal, bool flipVertical)
	{
		SDL_FRect frect;
		frect.h = rect.height;
		frect.w = rect.width;
		frect.x = (rect.x - rect.width / 2) - cameraPos.x + winSizeX / 2;
		frect.y = (rect.y - rect.height / 2) - cameraPos.y + winSizeY / 2;

		SDL_FlipMode flipMode = SDL_FLIP_NONE;
		if (flipHorizontal && flipVertical) flipMode = SDL_FLIP_HORIZONTAL_AND_VERTICAL;
		else if (flipHorizontal) flipMode = SDL_FLIP_HORIZONTAL;
		else if (flipVertical) flipMode = SDL_FLIP_VERTICAL;

		if (!SDL_RenderTextureRotated(renderer.get(), &tex, NULL, &frect, angle, NULL, flipMode)) {
			std::cout << SDL_GetError();
		};
		return 0;
	}

	int Renderer::Update() {

		return 0;
	}

	int Renderer::EndFrame()
	{


		ImGui::Render();

		ImGuiIO& io = ImGui::GetIO();
		SDL_SetRenderScale(renderer.get(), io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);

		ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer.get());

		SDL_RenderPresent(renderer.get());

		return 0;
	}

	SDL_Renderer& Solar::Renderer::GetSDLRenderer()
	{
		return *renderer.get();
	}
}