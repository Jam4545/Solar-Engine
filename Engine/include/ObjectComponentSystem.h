#pragma once
#include <memory>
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

		void Update();

	};
}