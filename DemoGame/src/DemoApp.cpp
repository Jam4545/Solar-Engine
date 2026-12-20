#include "DemoApp.h"
#include "TitleScreenScene.h"
#include "DemoScene.h"
#include "Engine.h"

void Demo::DemoApp::Begin()
{
	BaseApplication::Begin();
	Solar::Engine::GetSceneManager().SwitchScenes<TitleScreenScene>();
}

void Demo::DemoApp::HandleInput()
{
	BaseApplication::HandleInput();
}

void Demo::DemoApp::Update()
{
	BaseApplication::Update();
	if (Solar::Engine::GetInputManager().IsKeyPressed(Solar::Key::ESCAPE)) EndApplication();
}

void Demo::DemoApp::Render()
{
	BaseApplication::Render();
}

void Demo::DemoApp::ImGuiRender() 
{
	BaseApplication::ImGuiRender();
	ImGui::Begin("ImGuiWindow");

	ImGui::Text(("FPS: " + std::to_string(Solar::Engine::GetTimeManager().FPS())).c_str());
	ImGui::Text(("DT: " + std::to_string(Solar::Engine::GetTimeManager().DeltaTime())).c_str());
	ImGui::End();
}

void Demo::DemoApp::End()
{
	BaseApplication::End();
}