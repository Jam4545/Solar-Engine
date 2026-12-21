#include "InputManager.h"

#include "Engine.h"


namespace Solar {

	SDL_Scancode KeyToSDLScancode(Key key)
	{
		switch (key)
		{
		case Key::A: return SDL_SCANCODE_A;
		case Key::B: return SDL_SCANCODE_B;
		case Key::C: return SDL_SCANCODE_C;
		case Key::D: return SDL_SCANCODE_D;
		case Key::E: return SDL_SCANCODE_E;
		case Key::F: return SDL_SCANCODE_F;
		case Key::G: return SDL_SCANCODE_G;
		case Key::H: return SDL_SCANCODE_H;
		case Key::I: return SDL_SCANCODE_I;
		case Key::J: return SDL_SCANCODE_J;
		case Key::K: return SDL_SCANCODE_K;
		case Key::L: return SDL_SCANCODE_L;
		case Key::M: return SDL_SCANCODE_M;
		case Key::N: return SDL_SCANCODE_N;
		case Key::O: return SDL_SCANCODE_O;
		case Key::P: return SDL_SCANCODE_P;
		case Key::Q: return SDL_SCANCODE_Q;
		case Key::R: return SDL_SCANCODE_R;
		case Key::S: return SDL_SCANCODE_S;
		case Key::T: return SDL_SCANCODE_T;
		case Key::U: return SDL_SCANCODE_U;
		case Key::V: return SDL_SCANCODE_V;
		case Key::W: return SDL_SCANCODE_W;
		case Key::X: return SDL_SCANCODE_X;
		case Key::Y: return SDL_SCANCODE_Y;
		case Key::Z: return SDL_SCANCODE_Z;

		case Key::UP: return SDL_SCANCODE_UP;
		case Key::DOWN: return SDL_SCANCODE_DOWN;
		case Key::LEFT: return SDL_SCANCODE_LEFT;
		case Key::RIGHT: return SDL_SCANCODE_RIGHT;

		case Key::SPACE: return SDL_SCANCODE_SPACE;
		case Key::ESCAPE: return SDL_SCANCODE_ESCAPE;
		case Key::BACKSPACE: return SDL_SCANCODE_BACKSPACE;
		case Key::ENTER: return SDL_SCANCODE_RETURN;
		case Key::LSHIFT: return SDL_SCANCODE_LSHIFT;
		case Key::RSHIFT: return SDL_SCANCODE_RSHIFT;
		case Key::LCONTROL: return SDL_SCANCODE_LCTRL;
		case Key::RCONTROL: return SDL_SCANCODE_RCTRL;
		case Key::LALT: return SDL_SCANCODE_LALT;
		case Key::RALT: return SDL_SCANCODE_RALT;
		default: return SDL_SCANCODE_UNKNOWN;
		}
	}
	
	void InputManager::Init() {
		std::cout << "Initialising Input Manager... ";
		for (int i = 0; i < 3; i++)
		{
			mouseButtonStates[i] = false;
			prevMouseButtonStates[i] = false;
		}
		std::cout << "Done\n";
	}

	void InputManager::UpdateEvents(SDL_Event* event) {
		if (event->button.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
			if (event->button.button == SDL_BUTTON_LEFT) mouseButtonStates[0] = true;
			if (event->button.button == SDL_BUTTON_MIDDLE) mouseButtonStates[1] = true;
			if (event->button.button == SDL_BUTTON_RIGHT) mouseButtonStates[2] = true;
		}

		if (event->button.type == SDL_EVENT_MOUSE_BUTTON_UP) {
			if (event->button.button == SDL_BUTTON_LEFT) mouseButtonStates[0] = false;
			if (event->button.button == SDL_BUTTON_MIDDLE) mouseButtonStates[1] = false;
			if (event->button.button == SDL_BUTTON_RIGHT) mouseButtonStates[2] = false;
		}

		// Mouse scrolling state
		mouseScrollDelta = 0;

		if (event->button.type == SDL_EVENT_MOUSE_WHEEL) {
			mouseScrollDelta = event->wheel.y;
		}

	}

	void InputManager::UpdateFixed()
	{
		// Ket keyboard state
		for (int i = 0; i < SDL_SCANCODE_COUNT; i++)
		{
			prevKeyStates[i] = keyStates[i];
		}
		const bool* SDLKeyStates = SDL_GetKeyboardState(NULL);
		for (int i = 0; i < SDL_SCANCODE_COUNT; i++)
		{
			keyStates[i] = SDLKeyStates[i];
		}

		// Get mouse button state
		for (int i = 0; i < 3; i++) {
			prevMouseButtonStates[i] = mouseButtonStates[i];
		}


		// Get mouse positon
		SDL_GetMouseState(&mousePosition.x, &mousePosition.y);
	}

	bool InputManager::IsKeyDown(Key key){
		return keyStates[KeyToSDLScancode(key)];
	}

	bool InputManager::IsKeyPressed(Key key) {
		if (!prevKeyStates[KeyToSDLScancode(key)] && keyStates[KeyToSDLScancode(key)]) {
			return true;
		};
		return false;
	}

	bool InputManager::IsKeyReleased(Key key) {
		if (prevKeyStates[KeyToSDLScancode(key)] && !keyStates[KeyToSDLScancode(key)]) {
			return true;
		}
		return false;
	}

	bool InputManager::IsMouseButtonDown(MouseButton button) {
		return mouseButtonStates[button];
	}

	bool InputManager::IsMouseButtonPressed(MouseButton button) {
		if (mouseButtonStates[button]) {
			int hello = 3 + 2;
		}
		if (!prevMouseButtonStates[button] && mouseButtonStates[button]) {
			return true;
		}
		return false;
	}

	bool InputManager::IsMouseButtonReleased(MouseButton button) {
		if (prevMouseButtonStates[button] && !mouseButtonStates[button]) {
			return true;
		}
		return false;
	}

	float2 InputManager::GetMousePos() {
		return mousePosition;
	}

	float2 InputManager::GetMouseWorldPos() {
		return mousePosition + Engine::GetRenderer().GetCameraPos() - Engine::GetRenderer().GetWindowSizeFloat() / 2;
	}

	int InputManager::GetMouseScrollWheelDelta() {
		return mouseScrollDelta;
	}
}