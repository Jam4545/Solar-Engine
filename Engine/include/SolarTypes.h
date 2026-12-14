#pragma once

namespace Solar
{
	struct Rect { // Stores position and size
		float x = 0.f;
		float y = 0.f;
		float width = 0.f;
		float height = 0.f;
	};

	struct Colour { //RBGA from 0 to 1
		float r = 1;
		float g = 1;
		float b = 1;
		float a = 1;
	};

	struct float2 {
		float2() = default;
		float2(float _x, float _y) : x(_x), y(_y) {};

		float x = 0, y = 0;
	};

	struct float3 {
		float x, y, z;
	};

	enum class Key {
		ESCAPE,
		SPACE,
		UP,
		DOWN,
		LEFT,
		RIGHT,
		W,
		A,
		S,
		D
	};

	enum MouseButton {
		LEFT_BUTTON = 0,
		MIDDLE_BUTTON = 1,
		RIGHT_BUTTON = 2
	};
}