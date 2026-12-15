#pragma once
#include <memory>

namespace Solar {
	class Renderer;
	class ObjectComponentSystem;
	class BaseApplication;
	class InputManager;
	class TimeManager;
	class ResourceManager;

	class Engine {
	public:
		Engine();
		~Engine();
		
		void Init();
		int Run(BaseApplication& application);

		Renderer& GetRenderer();
		ObjectComponentSystem& GetOCS();
		InputManager& GetInputManager();
		TimeManager& GetTimeManager();
		ResourceManager& GetResourceManager();

	private:
		struct Impl;
		std::unique_ptr<Impl> impl;

		bool fixedTimeRate;
	};
}