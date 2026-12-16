#include "TimeManager.h"

using namespace std::chrono;

namespace Solar {
	void TimeManager::Update() {

		timeLastFrame = timeNow;
		timeNow = clock.now();

		deltaTime = duration_cast<duration<float, std::milli>>(timeNow - timeLastFrame).count() / 1000;
		fps = (1.f / deltaTime);
	}

	float TimeManager::DeltaTime() {
		return deltaTime;
	}

	float TimeManager::FPS() {
		return fps;
	}
}