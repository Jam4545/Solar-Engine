#pragma once
#include "BaseApplication.h"
#include "Engine.h"

namespace Solar {
	class SceneManager {
	public:
		template<typename SceneClass>
		inline void SwitchScenes() {
			if(application->currentScene) application->currentScene->End(*engine);
			application->currentScene.reset();
			application->currentScene = std::make_unique<SceneClass>();
			application->currentScene->Begin(*engine);
		}
	private:
		BaseApplication* application;
		Engine* engine;

		friend class Engine;
	};
}