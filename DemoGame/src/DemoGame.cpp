#include "DemoGame.h"

void Demo::DemoGame::Begin(Solar::Engine& engine)
{
	demoScene = new DemoScene();

	currentScene = demoScene;

	currentScene->Begin(engine);
}

void Demo::DemoGame::HandleInput(Solar::Engine& engine, Solar::TimeManager& time)
{
	BaseApplication::HandleInput(engine, time);
}

void Demo::DemoGame::Update(Solar::Engine& engine, Solar::TimeManager& time)
{
	BaseApplication::Update(engine, time);
}

void Demo::DemoGame::Render(Solar::Engine& engine, Solar::TimeManager& time)
{
	BaseApplication::Render(engine, time);
}

void Demo::DemoGame::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	BaseApplication::ImGuiRender(engine, time);

	ImGui::Begin("ImGuiWindow");

	ImGui::Text(("FPS: " + std::to_string(engine.GetTimeManager().FPS())).c_str());
	ImGui::Text(("Delta time: " + std::to_string(engine.GetTimeManager().DeltaTime())).c_str());

	ImGui::End();

}