#include "Component.h"
#include "Renderer.h"
#include "GameObject.h"

namespace Solar {

	Solar::RenderComponent::RenderComponent(GameObject* _parentObject, Renderer& _renderer) : Component(_parentObject), renderer(&_renderer) {};

	void RenderComponent::Init() {

		tex = "Resources/cat.png"; // Set default texture
	}

	void RenderComponent::Update() {
		auto transform = parentObject->GetComponent<Transform>();
		Rect testRect = Rect(transform->translation.x, transform->translation.y, transform->scale.x, transform->scale.y);
		renderer->RenderSprite(testRect, Colour(1, 1, 1, 1), "Resources/cat.png");
	}
}