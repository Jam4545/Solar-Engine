#include "Systems/LevelFinishSystem.h"

#include "Components/PlayerInputComponent.h"
#include "Components/LevelFinishComponent.h"

#include "TitleScreenScene.h"
#include "DemoScene2.h"

void LevelFinishSystem::HandleInput(entt::registry& reg) {
	auto lfView = reg.view<LevelFinishComponent>();
	for (auto& ent : lfView) {
		auto& lfComp = lfView.get<LevelFinishComponent>(ent);
		if (lfComp.hit && Solar::Engine::GetInputManager().IsKeyPressed(lfComp.endKey)) {
			Engine::GetSceneManager().SwitchScenes<DemoScene2>();
		}
	}
}

void LevelFinishSystem::Update(entt::registry& reg) {
	auto lfView = reg.view<LevelFinishComponent, Solar::ColliderComponent, Solar::Transform>();
	auto playerView = reg.view<PlayerInputComponent, Solar::ColliderComponent, Solar::Transform>();

	for (auto& lfEnt : lfView) {
		auto& lfComp = lfView.get<LevelFinishComponent>(lfEnt);

		for (auto& playerEnt : playerView) {
			
			auto& playerCollider = playerView.get<Solar::ColliderComponent>(playerEnt);
			if (playerCollider.IsTouching(lfEnt)) {
				
				lfComp.hit = true;
			}

		}
	}
}

void LevelFinishSystem::ImGuiRender(entt::registry& reg) {
	auto lfView = reg.view<LevelFinishComponent>();
	
	for (auto& ent : lfView) {
		auto& lfComp = lfView.get<LevelFinishComponent>(ent);
		if (lfComp.hit) {
			ImGui::Begin("Level Clear Window");
			ImGui::Text("Level Clear\nPress backspace to return to title screen");
			ImGui::SetWindowPos(ImVec2(500, 200));
			ImGui::SetWindowSize(ImVec2(300, 100));
			ImGui::End();
		}
	}
}