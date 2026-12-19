#include "Systems/RenderSystem.h"
#include "Components/RenderComponent.h"
#include "Components/TransformComponent.h"
#include "Components/CameraFollowComponent.h"
#include "Engine.h"

namespace Solar {
	void RenderSystem::Render(entt::registry& reg)
	{
		// Get the camera position, if no camera objects are found, keep at (0,0)
		auto camView = reg.view<Solar::Transform, CameraFollowComponent>();
	
		for (auto& camEnt : camView) {
			Engine::GetRenderer().SetCameraPos(camView.get<Solar::Transform>(camEnt).GetPosition());
		}

		auto view = reg.view<RenderComponent, Solar::Transform>();


		for (int i = RenderComponent::minRenderLayer; i < RenderComponent::maxRenderLayer; i++) {
			for (auto& entity : view) {
				auto& renderComp = view.get<RenderComponent>(entity);
				if (renderComp.show && renderComp.renderLayer == i) {
					auto& transComp = view.get<Solar::Transform>(entity);
					Rect rect = Rect(transComp.GetPosition().x, transComp.GetPosition().y, transComp.GetScale().x, transComp.GetScale().y);

					Engine::GetRenderer().RenderSprite(rect, transComp.GetRotationAngleDegrees(), 
						Engine::GetResourceManager().GetTexture(renderComp.tex), renderComp.flipHorizontal, renderComp.flipVertical);
				}
			}
		}
	}
}