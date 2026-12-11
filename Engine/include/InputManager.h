#pragma once
#include "SolarTypes.h"

namespace Solar {
	class InputManager {
	public:
		void Update();

		bool IsKeyDown(Key key);
		bool IsKeyPressed(Key key);
		bool IsKeyReleased(Key key);

		bool IsMouseButtonPressed(MouseButton button);
	private:
		bool keyStates[512];
		bool prevKeyStates[512];
	};
}