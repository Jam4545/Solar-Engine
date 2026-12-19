#pragma once
#include "Solar.h"

class DemoScene : public Solar::Scene {
public:
	void Begin();
	void HandleInput();
	void Update();
	void Render();
	void ImGuiRender();
private:
	entt::entity player;
	entt::entity playerChild;
	entt::entity floorObj1;
	entt::entity floorObj2;
	entt::entity floorObj3;
	entt::entity finishBox;
};