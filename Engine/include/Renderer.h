#pragma once
#include <SolarTypes.h>
#include <SDL3/SDL.h>
#include <memory>
#include "Components/RenderComponent.h"

namespace Solar {

	class Renderer {
	public:
		Renderer();
		~Renderer();

		void Init();
		void Shutdown();

		int BeginFrame();
		int RenderSprite(Rect rect, Colour col, const char* texFilePath);
		int Update();
		int EndFrame();


	private:
		std::unique_ptr<SDL_Window> window;
		std::unique_ptr<SDL_Renderer> renderer;

		int winSizeX = 800;
		int winSizeY = 600;

		friend class RenderComponent;
	};
}