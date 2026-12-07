#include "Engine.h"
#include "DemoGame.h"
#include "GameObject.h"
#include "Component.h"
#include "ObjectComponentSystem.h"
#include "imgui.h"

void Demo::DemoGame::Begin(Solar::Engine& engine)
{
	auto& OCS = engine.GetOCS();
	auto testObj = OCS.CreateGameObject();
	OCS.AddComponent<Solar::Transform>(testObj);

	//OCS.AddComponent<Solar::RenderComponent>(testObj, engine.GetRenderer());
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