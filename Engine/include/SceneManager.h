#pragma once
#include "BaseApplication.h"

namespace Solar {
	class SceneManager {
	public:
		template<typename SceneClass>
		inline void SwitchScenes() {
			if(application->currentScene) application->currentScene->End();
			application->currentScene.reset();
			application->currentScene = std::make_unique<SceneClass>();
			application->currentScene->Begin();
		}
	private:
		BaseApplication* application;

		friend class Engine;
	};
}