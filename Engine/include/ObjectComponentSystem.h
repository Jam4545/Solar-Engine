#pragma once
#include <memory>
#include <vector>
#include <entt/entt.hpp>
#include <iostream>

#include "Components/Component.h"

using entt::entity;
using entt::registry;

namespace Solar {
	class EntityComponentSystem {
	public:
		EntityComponentSystem();
		~EntityComponentSystem();

		entity CreateGameObject();
		entity CreateGameObject(std::string tag);

		void DestroyGameObject(entity ent);

		// Returns the first object found with tag, returns entt::null if none are found;
		entity GetAnyObjectByTag(std::string tag);

		// Returns a vector of all objects found with tag, returns empty vector if none are found;
		std::vector<entity> GetAllObjectsByTag(std::string tag);

		template<typename Comp, class... Args> 
		inline Comp& AddComponent(entity ent, Args&&... args) {
			if (reg->all_of<Comp>(ent)) {
				std::cout << "Entity already has component!\n";
			}
			return reg->emplace<Comp>(ent, std::forward<Args>(args)...);
		}

		template<typename Comp>
		inline Comp& GetComponent(entity ent) {
			assert(reg->valid(ent)); // This is not a valid entity!
			return reg->get<Comp>(ent);
		}

		// Sets a pointer to the current registry for entity and component creation, called automatically on the default registry, so you should only need to use this if you're creating your own registries
		inline void SetCurrentRegistry(registry* _reg) { reg = _reg; };
	private:

		void Init();

		void Update();
		registry* reg;

		friend class Engine;
	};
}