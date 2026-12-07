#include "ObjectComponentSystem.h"
#include "ObjectComponentSystem.h"
#include "Component.h"
#include "GameObject.h"

#include <vector>

namespace Solar {

	struct ObjectComponentSystem::Impl {
		std::vector<std::unique_ptr<GameObject>> gameObjects;
	};

	ObjectComponentSystem::ObjectComponentSystem() { }

	ObjectComponentSystem::~ObjectComponentSystem() { }

	void ObjectComponentSystem::Init() {
		impl = std::make_unique<Impl>();
	}

	GameObject& ObjectComponentSystem::CreateGameObject() { // Creates and returns a reference to a new game object
		impl->gameObjects.push_back(std::make_unique<GameObject>());
		return *impl->gameObjects[impl->gameObjects.size() - 1];
	}

	int ObjectComponentSystem::GetNumObjects()
	{
		return impl->gameObjects.size();
	}

	template<class Comp> std::vector<GameObject&>& ObjectComponentSystem::FindObjectsWithComponent()
	{
		std::vector<GameObject&>& result;
		for(int i = 0; i < impl->gameObjects.size(); i++)
		{
			auto component = impl->gameObjects[i]->GetComponent<Comp>();
			if (component) {
				//result.push_back(impl->gameObjects[i].get());
			}
		}

		return result;
	};

	void ObjectComponentSystem::Update()
	{
		for (auto& object : impl->gameObjects) {
			for (auto& component : object->GetComponents()) {
				component.get()->Update();
			}
		}
	}
}