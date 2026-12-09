#include "RenderSystem.h"
#include "RenderComponent.h"
#include "TransformComponent.h"

namespace Solar {
	void RenderSystem::Update(entt::registry& reg)
	{
		auto view = reg.view<RenderComponent>();

		for (auto entity : view) {
			auto& renderComp = view.get<RenderComponent>(entity);
			auto transform = impl->parent->GetComponent<Transform>();
			Rect testRect = Rect(transform->translation.x, transform->translation.y, transform->scale.x, transform->scale.y);
			renderComp->renderer->RenderSprite(testRect, Colour(1, 1, 1, 1), "Resources/cat.png");

		}
	}
}