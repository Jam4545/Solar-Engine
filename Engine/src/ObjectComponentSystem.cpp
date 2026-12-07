#include "ObjectComponentSystem.h"
#include "Component.h"
#include "GameObject.h"

#include <vector>
#include <entt/entt.hpp>

namespace Solar {

	struct ObjectComponentSystem::Impl {
		entt::registry registry;
	};

	ObjectComponentSystem::ObjectComponentSystem() = default;

	ObjectComponentSystem::~ObjectComponentSystem() = default;

	void ObjectComponentSystem::Init() {
		impl = std::make_unique<Impl>();
	}

	entt::entity ObjectComponentSystem::CreateGameObject()
	{
		auto object = impl->registry.create();
		return object;
	};

	template<class Comp, class... Args> void ObjectComponentSystem::AddComponent(entt::entity ent, Args&&... args)
	{
		auto comp = impl->registry.emplace<Comp>(ent, std::forward<Args>(args)...);
	}

	template void ObjectComponentSystem::AddComponent<Solar::Transform>(entt::entity ent);

	void ObjectComponentSystem::Update()
	{

	};
}