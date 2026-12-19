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
	entity player;
	entity playerChild;
	entity floorObj1;
	entity floorObj2;
	entity floorObj3;
	entity finishBox;
};