#include "DemoGame.h"
#include "TitleScreenScene.h"
#include "DemoScene.h"
#include "Engine.h"

void Demo::DemoGame::Begin()
{
	Solar::Engine::GetSceneManager().SwitchScenes<TitleScreenScene>();
}

void Demo::DemoGame::HandleInput()
{
	BaseApplication::HandleInput();
}

void Demo::DemoGame::Update()
{
	BaseApplication::Update();
	if (Solar::Engine::GetInputManager().IsKeyPressed(Solar::Key::ESCAPE)) EndApplication();
}

void Demo::DemoGame::Render()
{
	BaseApplication::Render();
}

void Demo::DemoGame::ImGuiRender() {
	BaseApplication::ImGuiRender();
	ImGui::Begin("ImGuiWindow");

	ImGui::Text(("FPS: " + std::to_string(Solar::Engine::GetTimeManager().FPS())).c_str());
	ImGui::Text(("DT: " + std::to_string(Solar::Engine::GetTimeManager().DeltaTime())).c_str());
	ImGui::End();
}