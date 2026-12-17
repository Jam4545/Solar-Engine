#include "ObjectComponentSystem.h"
#include "Components/Component.h"
#include "Components/TransformComponent.h"
#include "Components/RenderComponent.h"
#include "Components/TagComponent.h"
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

	entt::entity ObjectComponentSystem::CreateGameObject(entt::registry& reg, std::string tag) {
		auto ent = CreateGameObject(reg);
		AddComponent<TagComponent>(reg, ent, tag);
		return ent;
	}

	void ObjectComponentSystem::DestroyGameObject(entt::registry& reg, entt::entity ent)
	{
		if (reg.valid(ent)) {
			reg.destroy(ent);
		}
	};

	entt::entity ObjectComponentSystem::GetAnyObjectByTag(entt::registry& reg, std::string tag) {
		auto view = reg.view<TagComponent>();
		for (auto& ent : view) {
			auto& comp = view.get<TagComponent>(ent);
			if (comp.tag == tag) return ent;
		}
		return entt::null;
	}

	std::vector<entt::entity> ObjectComponentSystem::GetAllObjectsByTag(entt::registry& reg, std::string tag) {
		std::vector<entt::entity> entityVec;

		auto view = reg.view<TagComponent>();
		for (auto& ent : view) {
			auto& comp = view.get<TagComponent>(ent);
			if (comp.tag == tag) entityVec.push_back(ent);
		}
		return entityVec;
	}

	void ObjectComponentSystem::Update()
	{

	};
}