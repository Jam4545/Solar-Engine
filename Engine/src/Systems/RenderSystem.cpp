#include "Systems/RenderSystem.h"
#include "Components/RenderComponent.h"
#include "Components/TransformComponent.h"

namespace Solar {
	void RenderSystem::Render(entt::registry& reg, Solar::TimeManager& time)
	{
		auto view = reg.view<RenderComponent, Solar::Transform>();

		for (auto& entity : view) {
			auto& renderComp = view.get<RenderComponent>(entity);
			auto& transComp = view.get<Solar::Transform>(entity);
			Rect rect = Rect(transComp.translation.x, transComp.translation.y, transComp.scale.x, transComp.scale.y);

			if (renderComp.tex) {
				renderer.RenderSprite(rect, Colour(1, 1, 1, 1), *renderComp.tex);
			}

		}
	}
}