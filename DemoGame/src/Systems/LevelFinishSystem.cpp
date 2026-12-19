#include "Systems/LevelFinishSystem.h"

#include "Components/PlayerInputComponent.h"
#include "Components/LevelFinishComponent.h"

void LevelFinishSystem::Update(entt::registry& reg, Solar::TimeManager& time) {
	auto lfView = reg.view<LevelFinishComponent, Solar::ColliderComponent, Solar::Transform>();
	auto playerView = reg.view<PlayerInputComponent, Solar::ColliderComponent, Solar::Transform>();

	for (auto& lfEnt : lfView) {
		for (auto& playerEnt : playerView) {
			
			auto& playerCollider = playerView.get<Solar::ColliderComponent>(playerEnt);
			if (playerCollider.IsTouching(lfEnt)) {
				int x = 2 + 3;
			}

		}
	}
}