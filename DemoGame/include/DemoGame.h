#pragma once
#include "Engine.h"

namespace Demo {
	class DemoGame : public Solar::BaseApplication {
	public:
		void Begin(Solar::Engine& engine);
		void Update(Solar::Engine& engine);
		void Render(Solar::Engine& engine);
	private:

	};
}