#pragma once
#include "Solar.h"

class TitleScreenScene : public Solar::Scene {
public:
	void Begin();

	void HandleInput();
	void Update();
	void Render();
	void ImGuiRender();

	void End();

private:
	entt::entity logo;
	entt::entity startButton;

	bool switchScene = false;
};