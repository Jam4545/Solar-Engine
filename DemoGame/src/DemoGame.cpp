#include "Engine.h"
#include "DemoGame.h"
#include "GameObject.h"
#include "Component.h"
#include "ObjectComponentSystem.h"
#include "imgui.h"

void Demo::DemoGame::Begin(Solar::Engine& engine)
{
	auto& testObj = engine.GetOCS().CreateGameObject();

	auto trans = testObj.AddComponent<Solar::Transform>();
	trans->translation = { 50.f,50.f };
	trans->scale = { 300.f,300.f };
	auto render = testObj.AddComponent<Solar::RenderComponent>(engine.GetRenderer());
}

void Demo::DemoGame::Update(Solar::Engine& engine)
{
	
}

void Demo::DemoGame::Render(Solar::Engine& engine)
{
	ImGui::Begin("ImGuiWindow");
	ImGui::ShowDemoWindow();
	ImGui::End();
}