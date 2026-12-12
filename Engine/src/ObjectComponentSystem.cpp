#include "ObjectComponentSystem.h"
#include "ObjectComponentSystem.h"
#include "Components/Component.h"
#include "Components/TransformComponent.h"
#include "Components/RenderComponent.h"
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
	}

	void ObjectComponentSystem::DestroyGameObject(entt::registry& reg, entt::entity ent)
	{
		if (reg.valid(ent)) {
			reg.destroy(ent);
		}
	};

	

	void ObjectComponentSystem::Update()
	{

	};
}