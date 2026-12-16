#pragma once
#include "BaseApplication.h"
#include "Engine.h"

namespace Solar {
	class SceneManager {
	public:
		template<typename SceneClass>
		inline void SwitchScenes() {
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