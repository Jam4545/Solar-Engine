#include "ObjectComponentSystem.h"
#include "Components/Component.h"
#include "Components/TransformComponent.h"
#include "Components/RenderComponent.h"
#include "GameObject.h"
#include "Engine.h"

#include <vector>
#include <entt/entt.hpp>

namespace Solar {

	ObjectComponentSystem::ObjectComponentSystem() = default;

	ObjectComponentSystem::~ObjectComponentSystem() = default;

	void ObjectComponentSystem::Init() {
	}

	entt::entity ObjectComponentSystem::CreateGameObject(entt::registry& reg)
	{
		auto object = reg.create();
		return object;
	};

	//template<class Comp, class... Args> void ObjectComponentSystem::AddComponent(entt::entity ent, Args&&... args)
	//{
	//	impl->registry.emplace<Comp>(ent, ent, std::forward<Args>(args)...);
	//}
	//template void ObjectComponentSystem::AddComponent<Solar::Transform>(entt::entity ent);
	//template void ObjectComponentSystem::AddComponent<Solar::RenderComponent>(entt::entity ent, Renderer& render);

	void ObjectComponentSystem::Update()
	{

	};
}