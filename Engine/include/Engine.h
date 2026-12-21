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
		static EntityComponentSystem& GetECS();
		static InputManager& GetInputManager();
		static TimeManager& GetTimeManager();
		static ResourceManager& GetResourceManager();
		static SceneManager& GetSceneManager();

	private:
		inline static std::shared_ptr<Renderer> renderer;
		inline static std::unique_ptr<EntityComponentSystem> entityComponentSystem;
		inline static std::unique_ptr<InputManager> inputManager;
		inline static std::unique_ptr<TimeManager> timeManager;
		inline static std::unique_ptr<ResourceManager> resourceManager;
		inline static std::unique_ptr<SceneManager> sceneManager;

		void End(BaseApplication& application);
	};
}