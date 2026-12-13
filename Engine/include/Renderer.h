#pragma once
#include <SolarTypes.h>
#include <SDL3/SDL.h>
#include <memory>

namespace Solar {

	class Renderer {
	public:
		Renderer();
		~Renderer();

		void Init();
		void Shutdown();

		int BeginFrame();
		int RenderSprite(Rect rect, float angle, Colour col, SDL_Texture& tex);
		int RenderSprite(Rect rect, float angle, Colour col, SDL_Texture& tex, float flipHorizontal, float flipVertical);
		int Update();
		int EndFrame();

		SDL_Renderer& GetSDLRenderer();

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

		friend class RenderComponent;
	};
}