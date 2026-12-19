#pragma once

struct float2 {
	float2() = default;
	float2(float _x, float _y) : x(_x), y(_y) {};

	float x = 0, y = 0;

	float2 operator+(const float2& temp)
	{
		return float2((x + temp.x), (y + temp.y));
	};

	float2 operator-(const float2& temp)
	{
		return float2((x - temp.x), (y - temp.y));
	};

	float2 operator*(const float& temp)
	{
		return float2((x * temp), (y * temp));
	};

	float2 operator/(const float& temp)
	{
		return float2((x / temp), (y / temp));
	};

	void operator+=(const float2& temp)
	{
		x += temp.x;
		y += temp.y;
	};

	void operator-=(const float2& temp)
	{
		x -= temp.x;
		y -= temp.y;
	};

	void operator*=(const float& temp)
	{
		x *= temp;
		y *= temp;
	};

	void operator/=(const float& temp)
	{
		x /= temp;
		y /= temp;
	};
};

struct float3 {
	float x, y, z;
};

struct float4 {
	float4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {};
	float x, y, z, w;
};

struct int2 {
	int2() = default;
	int2(int _x, int _y) : x(_x), y(_y) {};
	int x, y;
};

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

	enum class Key {
		A, B, C, D, E, F, G, H, I, J, K, L, M,
		N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
		UP,
		DOWN,
		LEFT,
		RIGHT,
		ESCAPE,
		SPACE,
		BACKSPACE,
		ENTER,
		LSHIFT, RSHIFT,
		LCONTROL, RCONTROL,
		LALT, RALT
	};

	enum MouseButton {
		LEFT_BUTTON = 0,
		MIDDLE_BUTTON = 1,
		RIGHT_BUTTON = 2
	};
}