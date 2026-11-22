#include "Component.h"
#include "Renderer.h"

namespace Solar {
	void RenderComponent::Init() {

		tex = "Resources/cat.png"; // Set default texture
	}

	void RenderComponent::Update() {
		Rect testRect = Rect(30, 30, 600, 300);
		//impl->renderer->RenderSprite(testRect, Colour(1, 1, 1, 1), "Resources/cat.png");
	}
}