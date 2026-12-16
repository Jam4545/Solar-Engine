#pragma once
#include <memory>

namespace Solar {
	class Renderer;
	class ObjectComponentSystem;
	class BaseApplication;
	class InputManager;
	class TimeManager;
	class ResourceManager;
	class SceneManager;

	class Engine {
	public:
		Engine();
		~Engine();
		
		void Init();
		int Run(BaseApplication& application);



		Renderer& GetRenderer();
		ObjectComponentSystem& GetECS();
		InputManager& GetInputManager();
		TimeManager& GetTimeManager();
		ResourceManager& GetResourceManager();
		SceneManager& GetSceneManager();

	private:
		struct Impl;
		std::unique_ptr<Impl> impl;

		void End(BaseApplication& application);
	};
}