#include "DemoScene.h"
#include "Scene.cpp"

DemoScene::Init() {
	impl->systems.push_back(std::make_unique<Solar::RenderSystem>())
}

DemoScene::Update() {

	Scene::Update();

}