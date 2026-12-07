#pragma once
#include <memory>

namespace Solar {
	class Renderer;
	class ObjectComponentSystem;
	class BaseApplication;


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