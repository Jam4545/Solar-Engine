#include "Components/Component.h"
#include "Components/RenderComponent.h"
#include "Renderer.h"
#include "GameObject.h"
#include <entt/entt.hpp>

namespace Solar {
	RenderComponent::RenderComponent(Renderer& _renderer, std::string texFilePath) : renderer(_renderer) {
		texture = std::make_unique<SDL_Texture>(IMG_LoadTexture(renderer.renderer.get(), "Resources/cat.png")); // Set default texture
	};
}