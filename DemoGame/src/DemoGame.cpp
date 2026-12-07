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

	//auto& transformables = engine.GetOCS().FindObjectsWithComponent<Solar::Transform>();
	//for (int i = 0; i < transformables.size(); i++) {
	//	auto transform = transformables[i].GetComponent<Solar::Transform>();
	//	ImGui::SliderFloat2(std::to_string(i).c_str(), &transform->translation.x, 0, 1000);
	//}
	ImGui::End();
}