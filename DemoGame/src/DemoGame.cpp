#include "Engine.h"
#include "DemoGame.h"
#include "GameObject.h"
#include "ObjectComponentSystem.h"
#include "imgui.h"
#include "Components/TransformComponent.h"
#include "Components/RenderComponent.h"
#include "Systems/RenderSystem.h"

void Demo::DemoGame::Begin(Solar::Engine& engine)
{
	currentScene = new Solar::Scene();
	auto& OCS = engine.GetOCS();
	auto testObj = OCS.CreateGameObject(currentScene->registry);

	auto& trans = OCS.AddComponent<Solar::Transform>(currentScene->registry, testObj);
	trans.translation = { 100.f, 100.f };
	trans.scale = { 200.f, 200.f };
	
	OCS.AddComponent<Solar::RenderComponent>(currentScene->registry, testObj, engine.GetRenderer(), "Resources/cat.png");

	currentScene->systems.push_back(std::make_unique<Solar::RenderSystem>());
}

void Demo::DemoGame::Update(Solar::Engine& engine)
{
	currentScene->Update();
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