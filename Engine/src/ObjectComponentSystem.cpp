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

	void ObjectComponentSystem::Update()
	{
		for (auto& object : impl->gameObjects) {
			for (auto& component : object->GetComponents()) {
				component.get()->Update();
			}
		}
	}
}