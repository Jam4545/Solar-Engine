#include "Scene.h"
#include "Scene.h"
#include "Scene.h"
#include "System.h"
#include <entt/entt.hpp>

namespace Solar {

	Scene::Scene()
	{

	}

	void Scene::Init()
	{

	}

	void Scene::HandleInput()
	{
		for (auto& system : systems) {
			system->HandleInput(registry);
		}
	}

	void Scene::Update()
	{
		for (auto& system : systems) {
			system->Update(registry);
		}
	}

	void Scene::Render()
	{
		for (auto& system : systems) {
			system->Render(registry);
		}
	}

	void Solar::Scene::ImGuiRender()
	{
		for (auto& system : systems) {
			system->ImGuiRender(registry);
		}
	}
}