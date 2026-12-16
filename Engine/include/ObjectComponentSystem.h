#pragma once
#include <memory>
#include <vector>
#include <entt/entt.hpp>
#include <iostream>

#include "Components/Component.h"

namespace Solar {
	class ObjectComponentSystem {
	public:
		ObjectComponentSystem();
		~ObjectComponentSystem();

		void Init();
		entt::entity CreateGameObject(entt::registry& reg);
		void DestroyGameObject(entt::registry& reg, entt::entity ent);

		template<typename Comp, class... Args> 
		inline Comp& AddComponent(entt::registry& reg, entt::entity ent, Args&&... args) {
			if (reg.all_of<Comp>(ent)) {
				std::cout << "Entity already has component!\n";
			}
			return reg.emplace<Comp>(ent, std::forward<Args>(args)...);
		}

		template<typename Comp>
		inline Comp& GetComponent(entt::registry& reg, entt::entity ent) {
			assert(reg.valid(ent)); // This is not a valid entity!
			return reg.get<Comp>(ent);
		}

		void Update();
	};
}