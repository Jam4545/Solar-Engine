#include "InputManager.h"
#include <SDL3/SDL.h>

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
	
	//int MouseButtonToSdlButton(MouseButton button) {
	//	switch (button)
	//	{
	//	case MouseButton::LEFT_BUTTON: return SDL_BUTTON_LEFT;
	//	case MouseButton::RIGHT_BUTTON: return SDL_BUTTON_RIGHT;
	//	}
	//}
	void InputManager::Update() {
		for (int i = 0; i < SDL_SCANCODE_COUNT; i++)
		{
			prevKeyStates[i] = keyStates[i];
		}
		const bool* SDLKeyStates = SDL_GetKeyboardState(NULL);
		for (int i = 0; i < SDL_SCANCODE_COUNT; i++)
		{
			keyStates[i] = SDLKeyStates[i];
		}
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

	bool InputManager::IsMouseButtonPressed(MouseButton button) {
		SDL_Event event;
		SDL_PollEvent(&event);

		switch (button)
		{
		case MouseButton::LEFT_BUTTON: {

			} break;
		}

		return false;
	}
}