#include "Systems/PlayerInputSystem.h"

#include "Components/PlayerInputComponent.h"

void PlayerInputSystem::HandleInput(entt::registry& reg, Solar::TimeManager& time)
{
	auto view = reg.view<Solar::Transform, PlayerInputComponent>();

	for (auto& entity : view) {
		auto& transComp = reg.get<Solar::Transform>(entity);
		auto& inputComp = reg.get<PlayerInputComponent>(entity);

		if (input.IsKeyDown(inputComp.leftKey)) {
			transComp.translation.x -= 10.f * time.DeltaTime();
		}
		if (input.IsMouseButtonDown(Solar::MouseButton::RIGHT_BUTTON)) {
			transComp.translation.x += 100.f * time.DeltaTime();
		}

		//transComp.translation = input.GetMousePos();
		//transComp.translation.x += input.GetMouseScrollWheelDelta();
	}
}
