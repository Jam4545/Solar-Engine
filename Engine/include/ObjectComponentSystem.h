#pragma once
#include <memory>
#include <vector>

namespace entt {
	enum class entity : std::uint32_t;
}

namespace Solar {
	class GameObject;

	class ObjectComponentSystem {
	private:

		struct Impl;
		std::unique_ptr<Impl> impl;
	public:
		ObjectComponentSystem();
		~ObjectComponentSystem();

		void Init();
		entt::entity CreateGameObject();
		template<typename Comp, class... Args> void AddComponent(entt::entity ent, Args&&... args);
		//template<typename Comp> std::vector<GameObject>& FindObjectsWithComponent(); // Returns a vector of all objects with the given component, returns null if none are found

		void Update();
	};
}