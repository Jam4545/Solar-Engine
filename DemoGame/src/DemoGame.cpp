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
}

void Demo::DemoGame::Render(Solar::Engine& engine, Solar::TimeManager& time)
{
	BaseApplication::Render(engine, time);
}

void Demo::DemoGame::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	BaseApplication::ImGuiRender(engine, time);
}