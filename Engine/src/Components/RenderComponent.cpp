#include "Components/Component.h"
#include "Renderer.h"
#include "GameObject.h"
#include <entt/entt.hpp>

namespace Solar {
	RenderComponent::RenderComponent(entt::entity _parentObject, Renderer& _renderer) : Component(_parentObject), renderer(&_renderer) {
		tex = "Resources/cat.png"; // Set default texture
	};
}