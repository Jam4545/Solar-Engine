#include "Scene.h"
#include "Systems/System.h"
#include "Systems/RenderSystem.h"
#include "Systems/ParentChildSystem.h"
#include "Systems/PhysicsSystem.h"

#include "Engine.h"

#include <iostream>
#include <entt/entt.hpp>

namespace Solar {

	Scene::Scene()
	{

	}

	void Scene::Begin()
	{
		Engine::GetECS().SetCurrentRegistry(&registry);

		worldDef = b2DefaultWorldDef();
		worldDef.gravity = b2Vec2(0.0f, 9.8f);
		worldDef.enableSleep = true;
		worldId = b2CreateWorld(&worldDef);

		systems.push_back(std::make_unique<Solar::RenderSystem>());
		systems.push_back(std::make_unique<Solar::ParentChildSystem>());
		systems.push_back(std::make_unique<Solar::PhysicsSystem>(worldId));
	}

	void Scene::HandleInput()
	{
		// Hacky solution to fix crashing on scene change
		switchedInto = false;

		for (auto& system : systems) {
			if(!switching && !switchedInto) system->HandleInput(registry);
		}
	}

	void Scene::Update()
	{
		for (auto& system : systems) {
			if (!switching && !switchedInto) system->Update(registry);
		}
	}

	void Scene::Render()
	{
		for (auto& system : systems) {
			if (!switching && !switchedInto) system->Render(registry);
		}
	}

	void Solar::Scene::ImGuiRender()
	{
		for (auto& system : systems) {
			if (!switching && !switchedInto)system->ImGuiRender(registry);
		}
	}

	void Scene::End() {
		for (auto& system : systems) {
			if (!systems.empty()) system.reset();
		}
		systems.clear();
		
		Engine::GetECS().SetCurrentRegistry(nullptr);
	}
}