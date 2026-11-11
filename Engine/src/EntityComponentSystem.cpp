#include "EntityComponentSystem.h"
#include "Component.h"

#include <vector>

namespace Solar {

	struct EntityComponentSystem::Impl {
		std::vector<std::unique_ptr<std::vector<Component>>> components;
	};

	EntityComponentSystem::EntityComponentSystem() { }

	EntityComponentSystem::~EntityComponentSystem() { }

	void EntityComponentSystem::Init() {
		impl = std::make_unique<Impl>();
	}

	void EntityComponentSystem::Update()
	{

	}
}