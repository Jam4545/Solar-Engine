#include "Systems/LevelFinishSystem.h"

#include "Components/PlayerInputComponent.h"
#include "Components/LevelFinishComponent.h"

void LevelFinishSystem::Update(entt::registry& reg, Solar::TimeManager& time) {
	auto lfView = reg.view<LevelFinishComponent, Solar::ColliderComponent>();
	auto playerView = reg.view<PlayerInputComponent, Solar::ColliderComponent>();

	//for (auto& lfEnt : lfView) {
	//	for (auto& playerEnt : playerView)
	//}
}