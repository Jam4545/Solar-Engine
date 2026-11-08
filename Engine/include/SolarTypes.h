#pragma once

namespace Solar
{
	struct Rect { // Stores position and size
		float x = 0.f;
		float y = 0.f;
		float width = 0.f;
		float height = 0.f;
	};

	struct Colour { //RBGA from 0 to 255
		int r = 255;
		int g = 255;
		int b = 255;
		int a = 255;
	};
}