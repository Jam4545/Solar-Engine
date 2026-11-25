#pragma once
#include <memory>

namespace Solar {

	class Engine;
	class Renderer;
	class ObjectComponentSystem;

	class BaseApplication {
	public:
		virtual void Begin(Engine& engine) = 0;
		virtual void Update(Engine& engine) = 0;
		virtual void Render(Engine& engine) = 0;
	};



	class Engine {
	public:
		Engine();
		~Engine();
		
		void Init();
		int Run(BaseApplication& application);

		Renderer& GetRenderer();
		ObjectComponentSystem& GetOCS();
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};
}