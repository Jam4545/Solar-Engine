#include "DemoScene.h"

void DemoScene::Init() {
	systems.push_back(std::make_unique<Solar::RenderSystem>());
}

void DemoScene::Update(Solar::Engine& engine, Solar::TimeManager& time) {

	Scene::Update(engine, time);
}

void DemoScene::Render(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::Render(engine, time);
}

void DemoScene::ImGuiRender(Solar::Engine& engine, Solar::TimeManager& time) {
	Scene::ImGuiRender(engine, time);
}