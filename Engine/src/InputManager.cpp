#include "InputManager.h"
#include "InputManager.h"

namespace Solar {

	SDL_Scancode KeyToSDLScancode(Key key)
	{
		switch (key)
		{
		case Key::ESCAPE: return SDL_SCANCODE_ESCAPE;
		case Key::SPACE: return SDL_SCANCODE_SPACE;
		case Key::UP: return SDL_SCANCODE_UP;
		case Key::DOWN: return SDL_SCANCODE_DOWN;
		case Key::LEFT: return SDL_SCANCODE_LEFT;
		case Key::RIGHT: return SDL_SCANCODE_RIGHT;
		case Key::W: return SDL_SCANCODE_W;
		case Key::A: return SDL_SCANCODE_A;
		case Key::S: return SDL_SCANCODE_S;
		case Key::D: return SDL_SCANCODE_D;
		default: return SDL_SCANCODE_UNKNOWN;
		}
	}
	
	void InputManager::Init() {
		for (int i = 0; i < 3; i++)
		{
			mouseButtonStates[i] = false;
			prevMouseButtonStates[i] = false;
		}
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

	int InputManager::GetMouseScrollWheelDelta() {
		return mouseScrollDelta;
	}
}