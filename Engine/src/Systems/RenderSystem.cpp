#include "Systems/RenderSystem.h"
#include "Components/RenderComponent.h"
#include "Components/TransformComponent.h"
#include "Engine.h"

namespace Solar {
	void RenderSystem::Render(entt::registry& reg, Solar::TimeManager& time)
	{
		auto view = reg.view<RenderComponent, Solar::Transform>();

		for (int i = RenderComponent::minRenderLayer; i < RenderComponent::maxRenderLayer; i++) {
			for (auto& entity : view) {
				auto& renderComp = view.get<RenderComponent>(entity);
				if (renderComp.show && renderComp.renderLayer == i) {
					auto& transComp = view.get<Solar::Transform>(entity);
					Rect rect = Rect(transComp.GetPosition().x, transComp.GetPosition().y, transComp.GetScale().x, transComp.GetScale().y);

					Engine::GetRenderer().RenderSprite(rect, transComp.GetRotationAngleDegrees(), Colour(1, 1, 1, 1), Engine::GetResourceManager().GetTexture(renderComp.tex), renderComp.flipHorizontal, renderComp.flipVertical);
				}
			}
		}
	}
}