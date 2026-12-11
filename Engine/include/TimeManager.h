#pragma once
#include <chrono>

namespace Solar {
	class TimeManager {
	public:
		void Update();

		float DeltaTime();
		float FPS();

	private:
		std::chrono::time_point<std::chrono::steady_clock>timeLastFrame;
		std::chrono::time_point<std::chrono::steady_clock>timeNow;
		float deltaTime = 0.f;
		float fps = 0.f;

		std::chrono::steady_clock clock;
	};
}