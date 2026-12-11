#include "InputManager.h"
#include <SDL3/SDL.h>

namespace Solar {

	SDL_Scancode KeyToScancode(Key key)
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

	void InputManager::Update() {
		prevKeyStates = keyStates;
   		keyStates = SDL_GetKeyboardState(NULL);
	}

	bool InputManager::IsKeyDown(Key key){
		return keyStates[KeyToScancode(key)];
	}
}