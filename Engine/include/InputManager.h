#pragma once
#include "SolarTypes.h"

namespace Solar {
	class InputManager {
	public:
		void Update();

		bool IsKeyDown(Key key);

	private:
		const bool* keyStates;
		const bool* prevKeyStates;
	};
}