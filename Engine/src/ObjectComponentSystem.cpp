#include "ObjectComponentSystem.h"
#include "Components/Component.h"
#include "Components/TransformComponent.h"
#include "Components/RenderComponent.h"
#include "Components/TagComponent.h"
#include "Engine.h"

#include <vector>
#include <entt/entt.hpp>

namespace Solar {

	EntityComponentSystem::EntityComponentSystem() = default;

	EntityComponentSystem::~EntityComponentSystem() = default;

	void EntityComponentSystem::Init() {
		std::cout << "Initialising Entity Component System... Done\n";
	}

	entt::entity EntityComponentSystem::CreateGameObject()
	{
		auto object = reg->create();
		return object;
	}

	entt::entity EntityComponentSystem::CreateGameObject(std::string tag) {
		auto ent = CreateGameObject();
		AddComponent<TagComponent>(ent, tag);
		return ent;
	}

	void EntityComponentSystem::DestroyGameObject(entt::entity ent)
	{
		if (reg->valid(ent)) {
			reg->destroy(ent);
		}
	};

	entt::entity EntityComponentSystem::GetAnyObjectByTag(std::string tag) {
		auto view = reg->view<TagComponent>();
		for (auto& ent : view) {
			auto& comp = view.get<TagComponent>(ent);
			if (comp.tag == tag) return ent;
		}
		return entt::null;
	}

	std::vector<entt::entity> EntityComponentSystem::GetAllObjectsByTag(std::string tag) {
		std::vector<entt::entity> entityVec;

		auto view = reg->view<TagComponent>();
		for (auto& ent : view) {
			auto& comp = view.get<TagComponent>(ent);
			if (comp.tag == tag) entityVec.push_back(ent);
		}
		return entityVec;
	}

	void EntityComponentSystem::Update()
	{

	};
}