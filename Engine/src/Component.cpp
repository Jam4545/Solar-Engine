#include "Component.h"
#include "Renderer.h"
#include "GameObject.h"
#include <entt/entt.hpp>

namespace Solar {
	
	// BASE COMPONENT //
	struct Component::Impl {
		entt::entity parent;
	};

	Component::Component(entt::entity parentEnt) {
		impl = std::make_unique<Impl>();
		impl->parent = parentEnt;

	}

	Component::~Component() = default;

	// TRANSFORM COMPONENT //
	Transform::Transform(entt::entity parentEnt) : Component(parentEnt) {

	}

	// RENDER COMPONENT //
	RenderComponent::RenderComponent(entt::entity _parentObject, Renderer& _renderer) : Component(_parentObject), renderer(&_renderer) {
		tex = "Resources/cat.png"; // Set default texture
	};

	void RenderComponent::Update() {
		//auto transform = impl->parent->GetComponent<Transform>();
		//Rect testRect = Rect(transform->translation.x, transform->translation.y, transform->scale.x, transform->scale.y);
		//renderer->RenderSprite(testRect, Colour(1, 1, 1, 1), "Resources/cat.png");
	}
}