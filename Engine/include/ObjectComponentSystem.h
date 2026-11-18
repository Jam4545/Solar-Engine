#pragma once
#include <memory>
namespace Solar {

	class ObjectComponentSystem {
	private:

		struct Impl;
		std::unique_ptr<Impl> impl;
	public:
		ObjectComponentSystem();
		~ObjectComponentSystem();

		void Init();

		template<typename T>
		inline void InitComponent(T newComponent) {

		}

		void Update();

	};
}