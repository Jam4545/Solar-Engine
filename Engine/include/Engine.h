#pragma once
#include <memory>

#include "Renderer.h"
#include "ObjectComponentSystem.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"

namespace Solar {
	class BaseApplication;

	class Engine {
	public:
		Engine();
		~Engine();
		
		void Init();
		int Run(BaseApplication& application);



		static Renderer& GetRenderer();
		static ObjectComponentSystem& GetECS();
		static InputManager& GetInputManager();
		static TimeManager& GetTimeManager();
		static ResourceManager& GetResourceManager();
		static SceneManager& GetSceneManager();

	private:
		static std::shared_ptr<Renderer> renderer;
		static std::unique_ptr<ObjectComponentSystem> objectComponentSystem;
		static std::unique_ptr<InputManager> inputManager;
		static std::unique_ptr<TimeManager> timeManager;
		static std::unique_ptr<ResourceManager> resourceManager;
		static std::unique_ptr<SceneManager> sceneManager;

		void End(BaseApplication& application);
	};
}