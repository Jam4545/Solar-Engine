#include "Scene.h"
#include "System.h"
#include <entt/entt.hpp>

namespace Solar {

	Scene::Scene() {

	}

	void Scene::Init() {

	}

	void Scene::Update() {
		for (auto& system : systems) {
			system->Update(registry);
		}
	}

	void Scene::Render() {

	}
}