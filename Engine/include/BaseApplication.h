#pragma once
#include <memory>

namespace Solar {
	class Engine;

	class BaseApplication {
	protected:
		struct Impl;
		std::unique_ptr<Impl> impl;
	public:
		BaseApplication();
		~BaseApplication();

		void InitApplication(Engine& engine);
		virtual void Begin(Engine& engine) = 0;
		virtual void Update(Engine& engine) = 0;
		virtual void Render(Engine& engine) = 0;
	};
}