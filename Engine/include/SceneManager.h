#pragma once
#include "BaseApplication.h"

namespace Solar {
	class SceneManager {
	public:
		template<typename SceneClass>
		inline void SwitchScenes() {
			if (application->currentScene) {
				application->currentScene->switching = true;
				application->currentScene->End();
				application->currentScene.reset();
			}
			application->currentScene = std::make_unique<SceneClass>();
			application->currentScene->Begin();

			Engine::GetRenderer().SetCameraPos({ 0, 0 });
		}
	private:
		BaseApplication* application;

		friend class Engine;
	};
}