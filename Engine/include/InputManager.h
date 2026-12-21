#pragma once
#include "SolarTypes.h"
#include <SDL3/SDL.h>

namespace Solar {
	class InputManager {
	public:

		bool IsKeyDown(Key key);
		bool IsKeyPressed(Key key);
		bool IsKeyReleased(Key key);

		bool IsMouseButtonDown(MouseButton button);
		bool IsMouseButtonPressed(MouseButton button);
		bool IsMouseButtonReleased(MouseButton button);

		float2 GetMousePos();
		float2 GetMouseWorldPos();

		int GetMouseScrollWheelDelta();
	private:
		void Init();
		void UpdateEvents(SDL_Event* event);
		void UpdateFixed();

		bool keyStates[512];
		bool prevKeyStates[512];

		bool mouseButtonStates[3];
		bool prevMouseButtonStates[3];

		float2 mousePosition;

		int mouseScrollDelta;

		friend class Engine;
	};
}