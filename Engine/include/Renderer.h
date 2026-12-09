#pragma once
#include <SolarTypes.h>
#include <memory>

namespace Solar {

	class Renderer {
	public:
		Renderer();
		~Renderer();

		void Init();

		int BeginFrame();
		int RenderSprite(Rect rect, Colour col, const char* texFilePath);
		int Update();
		int EndFrame();

	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};
}