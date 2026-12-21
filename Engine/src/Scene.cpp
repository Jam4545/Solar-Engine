#include "Scene.h"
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
		for (auto& system : systems) {
			if(!switching) system->HandleInput(registry);
			else return;
		}
	}

	void Scene::Update()
	{
		for (auto& system : systems) {
			if (!switching) system->Update(registry);
			else return;
		}
	}

	void Scene::Render()
	{
		for (auto& system : systems) {
			if (!switching) system->Render(registry);
			else return;
		}
	}

	void Solar::Scene::ImGuiRender()
	{
		for (auto& system : systems) {
			if (!switching)system->ImGuiRender(registry);
			else return;
		}
	}

	void Scene::End() {
		for (auto& system : systems) {
			if (!systems.empty()) system.reset();
		}
		systems.clear();
		
		Engine::GetECS().SetCurrentRegistry(nullptr);
		Engine::GetResourceManager().UnloadAll();
	}

	void Solar::Scene::SetGravity(float2 gravity)
	{
		worldDef.gravity = b2Vec2(gravity.x, gravity.y);
	}
}