#include "Renderer.h"

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlgpu3.h"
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
		SDL_GPUDevice* gpu_device;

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

		impl->gpu_device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL, false, NULL);
		
		if (!SDL_ClaimWindowForGPUDevice(impl->gpu_device, impl->window.get())) {
			std::cout << SDL_GetError();
		};
		SDL_SetGPUSwapchainParameters(impl->gpu_device, impl->window.get(), SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_VSYNC);
		impl->renderer.reset(SDL_CreateRenderer(impl->window.get(), nullptr));

		// Setup Dear ImGui context
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch

		// Setup Platform/Renderer backends
		ImGui_ImplSDL3_InitForSDLGPU(impl->window.get());
		ImGui_ImplSDLGPU3_InitInfo init_info = {};
		init_info.Device = impl->gpu_device;
		init_info.ColorTargetFormat = SDL_GetGPUSwapchainTextureFormat(impl->gpu_device, impl->window.get());
		init_info.MSAASamples = SDL_GPU_SAMPLECOUNT_1;                      // Only used in multi-viewports mode.
		init_info.SwapchainComposition = SDL_GPU_SWAPCHAINCOMPOSITION_SDR;  // Only used in multi-viewports mode.
		init_info.PresentMode = SDL_GPU_PRESENTMODE_VSYNC;
		ImGui_ImplSDLGPU3_Init(&init_info);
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

		SDL_SetRenderDrawColor(impl->renderer.get(), 255, 223, 186, 255);
		SDL_RenderClear(impl->renderer.get());

		ImGui_ImplSDLGPU3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();
		ImGui::ShowDemoWindow();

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

	int Renderer::EndFrame()
	{

		ImGui::Render();

		SDL_GPUCommandBuffer* command_buffer = SDL_AcquireGPUCommandBuffer(impl->gpu_device); // Acquire a GPU command buffer
		SDL_GPUTexture* swapchain_texture;
		SDL_WaitAndAcquireGPUSwapchainTexture(command_buffer, impl->window.get(), &swapchain_texture, nullptr, nullptr); // Acquire a swapchain texture

		ImDrawData* draw_data = ImGui::GetDrawData();
		ImGui_ImplSDLGPU3_PrepareDrawData(draw_data, command_buffer);

		// Setup and start a render pass
		SDL_GPUColorTargetInfo target_info = {};
		target_info.texture = swapchain_texture;
		target_info.clear_color = SDL_FColor{ 0.50f, 0.50f, 0.50f, 1.0f };
		target_info.load_op = SDL_GPU_LOADOP_LOAD;
		target_info.store_op = SDL_GPU_STOREOP_STORE;
		target_info.mip_level = 0;
		target_info.layer_or_depth_plane = 0;
		target_info.cycle = false;
		SDL_GPURenderPass* render_pass = SDL_BeginGPURenderPass(command_buffer, &target_info, 1, nullptr);

		// Render ImGui

		ImGui_ImplSDLGPU3_RenderDrawData(draw_data, command_buffer, render_pass);

		SDL_EndGPURenderPass(render_pass);

		SDL_RenderPresent(impl->renderer.get());

		SDL_SubmitGPUCommandBuffer(command_buffer);

		return 0;
	}
}