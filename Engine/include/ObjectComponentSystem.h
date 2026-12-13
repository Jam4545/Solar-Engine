#pragma once
#include <memory>
#include <vector>
#include <entt/entt.hpp>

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
			return reg.emplace<Comp>(ent, std::forward<Args>(args)...);
		}

		template<typename Comp>
		inline Comp& GetComponent(entt::registry& reg, entt::entity ent) {
			return reg.get<Comp>(ent);
		}

		void Update();
	};
}