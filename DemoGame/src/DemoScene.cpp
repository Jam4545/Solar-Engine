#include "DemoScene.h"

void DemoScene::Init() {
	systems.push_back(std::make_unique<Solar::RenderSystem>());
}

void DemoScene::Update() {

	Scene::Update();
}

void DemoScene::Render() {
	Scene::Render();
}

void DemoScene::ImGuiRender() {
	Scene::ImGuiRender();
}