#include "Systems/RenderSystem.h"
#include "Components/RenderComponent.h"
#include "Components/TransformComponent.h"

namespace Solar {
	void RenderSystem::Update(entt::registry& reg)
	{
		auto view = reg.view<RenderComponent, Solar::Transform>();

		for (auto entity : view) {
			auto& renderComp = view.get<RenderComponent>(entity);
			auto& transComp = view.get<Solar::Transform>(entity);
			Rect testRect = Rect(transComp.translation.x, transComp.translation.y, transComp.scale.x, transComp.scale.y);
			renderComp.renderer.RenderSprite(testRect, Colour(1, 1, 1, 1), *renderComp.texture.get());

		}
	}
}