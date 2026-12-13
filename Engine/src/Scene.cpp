#include "Scene.h"
#include "Systems/System.h"
#include "Systems/RenderSystem.h"
#include "Systems/ParentChildSystem.h"
#include <entt/entt.hpp>

namespace Solar {

	Scene::Scene()
	{

	}

	void Scene::Begin(Engine& engine)
	{
		systems.push_back(std::make_unique<Solar::RenderSystem>(engine.GetRenderer(), engine.GetResourceManager()));
		systems.push_back(std::make_unique<Solar::ParentChildSystem>());
	}

	void Scene::HandleInput(Engine& engine, TimeManager& time)
	{
		for (auto& system : systems) {
			system->HandleInput(registry, time);
		}
	}

	void Scene::Update(Engine& engine, TimeManager& time)
	{
		for (auto& system : systems) {
			system->Update(registry, time);
		}
	}

	void Scene::Render(Engine& engine, TimeManager& time)
	{
		for (auto& system : systems) {
			system->Render(registry, time);
		}
	}

	void Solar::Scene::ImGuiRender(Engine& engine, TimeManager& time)
	{
		for (auto& system : systems) {
			system->ImGuiRender(registry, time);
		}
	}
}