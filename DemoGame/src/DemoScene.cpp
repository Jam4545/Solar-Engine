#include "DemoScene.h"

void DemoScene::Begin() {
	// Default scene function
	Scene::Begin();
}

void DemoScene::HandleInput() {
	Scene::HandleInput();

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

void DemoScene::End() {
	Solar::Scene::End();
}