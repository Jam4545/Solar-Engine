#pragma once
#include "BaseApplication.h"

namespace Solar {
	class SceneManager {
	public:

		template<typename SceneClass>
		inline void SwitchScenes() {
			switchingScene = true;
			sceneToSwitchTo = std::make_unique<SceneClass>();
		}
	private:
		BaseApplication* application;
		
		std::unique_ptr<Scene> sceneToSwitchTo;

		bool switchingScene = false;

		friend class Engine;
	};
}