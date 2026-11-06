#pragma once

#include <memory>

namespace Solar {

	class Renderer {
	public:
		Renderer();
		~Renderer();

		void Init();
		int Render();

	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};
}