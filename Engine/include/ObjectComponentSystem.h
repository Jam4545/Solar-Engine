#pragma once
#include <memory>
#include <vector>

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
		GameObject& CreateGameObject();
		int GetNumObjects();
		template<typename Comp> std::vector<GameObject&>& FindObjectsWithComponent(); // Returns a vector of all objects with the given component, returns null if none are found

		void Update();
	};
}