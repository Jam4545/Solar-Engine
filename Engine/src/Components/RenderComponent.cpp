#include "Components/Component.h"
#include "Components/RenderComponent.h"
#include "Renderer.h"
#include "GameObject.h"
#include <entt/entt.hpp>

namespace Solar {
	RenderComponent::RenderComponent(Renderer& _renderer) : renderer(_renderer) {
		tex = "Resources/cat.png"; // Set default texture
	};
}