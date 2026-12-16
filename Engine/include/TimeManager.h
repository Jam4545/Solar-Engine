#pragma once
#include <chrono>

namespace Solar {
	class TimeManager {
	public:
		void Update();

		float DeltaTime();
		float FPS();
	private:
		std::chrono::steady_clock::time_point timeLastFrame;
		std::chrono::steady_clock::time_point timeNow;
		float deltaTime = 0.f;
		float fps = 0.f;

		std::chrono::steady_clock clock;

		//float fixedTimeRate = 1 / 60.f;
		//bool fixedFrameRate = true;
	};
}