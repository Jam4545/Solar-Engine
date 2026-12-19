#pragma once
#include <SolarTypes.h>
#include <SDL3/SDL.h>
#include <memory>

#include "SolarTypes.h"

namespace Solar {

	class Renderer {
	public:
		Renderer();
		~Renderer();

		void Init();
		void Shutdown();

		int BeginFrame();
		int RenderSprite(Rect rect, float angle, SDL_Texture& tex);
		int RenderSprite(Rect rect, float angle, SDL_Texture& tex, float flipHorizontal, float flipVertical);
		int Update();
		int EndFrame();

		SDL_Renderer& GetSDLRenderer();
		void SetBackGroundColour(float4 newCol) { backgroundCol = newCol; };

		int2 GetWindowSize() { return int2(winSizeX, winSizeY); };
		float2 GetWindowSizeFloat() { return float2((float)winSizeX, (float)winSizeY); };

		void SetCameraPos(float2 newPos) { cameraPos = newPos; };
		float2 GetCameraPos() { return cameraPos; };

	private:
		struct SDLWindowDeleter {
			void operator()(SDL_Window* window) { SDL_DestroyWindow(window); };
		};
		struct SDLRendererDeleter {
			void operator()(SDL_Renderer* renderer) { SDL_DestroyRenderer(renderer); };
		};

		std::unique_ptr<SDL_Window, SDLWindowDeleter> window;
		std::unique_ptr<SDL_Renderer, SDLRendererDeleter> renderer;

		int winSizeX = 1200;
		int winSizeY = 800;

		float2 cameraPos = { (float)winSizeX / 2, (float)winSizeY / 2};

		float4 backgroundCol = { 0.f,0.f,0.f,1.f };

		friend class RenderComponent;
	};
}