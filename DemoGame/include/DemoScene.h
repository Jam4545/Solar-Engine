#pragma once
#include "Solar.h"

class DemoScene : public Solar::Scene {
public:
	void Init();
	void Update();
	void Render();
	void ImGuiRender();
private:
};