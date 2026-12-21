#include "DemoApp.h"
#include "DemoScene.h"

void Demo::DemoApp::Begin()
{
	Solar::Engine::GetSceneManager().SwitchScenes<DemoScene>();
}

void Demo::DemoApp::HandleInput()
{
	BaseApplication::HandleInput();
}

void Demo::DemoApp::Update()
{
	BaseApplication::Update();
}

void Demo::DemoApp::Render()
{
	BaseApplication::Render();
}

void Demo::DemoApp::ImGuiRender() 
{
	BaseApplication::ImGuiRender();
}

void Demo::DemoApp::End()
{
	
}