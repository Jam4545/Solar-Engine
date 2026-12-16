#include "DemoGame.h"
#include "TitleScreenScene.h"
#include "DemoScene.h"

void Demo::DemoGame::Begin(Solar::Engine& engine)
{
	engine.GetSceneManager().SwitchScenes<TitleScreenScene>();
}

void Demo::DemoGame::HandleInput(Solar::Engine& engine, Solar::TimeManager& time)
{
	BaseApplication::HandleInput(engine, time);
}

void Demo::DemoGame::Update(Solar::Engine& engine, Solar::TimeManager& time)
{
	BaseApplication::Update(engine, time);
	if (engine.GetInputManager().IsKeyPressed(Solar::Key::ESCAPE)) EndApplication(engine);
}

void Demo::DemoGame::Render(Solar::Engine& engine, Solar::TimeManager& time)
{
	BaseApplication::Render(engine, time);
}

void Demo::DemoGame::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	BaseApplication::ImGuiRender(engine, time);
	ImGui::Begin("ImGuiWindow");

	ImGui::Text(("FPS: " + std::to_string(engine.GetTimeManager().FPS())).c_str());
	ImGui::Text(("DT: " + std::to_string(engine.GetTimeManager().DeltaTime())).c_str());
	ImGui::End();
}