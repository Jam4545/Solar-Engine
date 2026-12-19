#include "Systems/FlickerSystem.h"
#include "Components/FlickerComponent.h"

void FlickerSystem::Update(entt::registry& reg) {
	 
	auto view = reg.view<Solar::RenderComponent, FlickerComponent>();

	for (auto& entity : view) {
		auto& rend = view.get<Solar::RenderComponent>(entity);
		auto& flicker = view.get<FlickerComponent>(entity);

		flicker.currentTime += Solar::Engine::GetTimeManager().DeltaTime();
		if (flicker.currentTime >= flicker.changeRate) {
			flicker.currentTime = 0;

			rend.show = !rend.show;
		}
	}
}