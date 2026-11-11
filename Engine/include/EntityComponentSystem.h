#pragma once
#include <memory>
namespace Solar {

	class EntityComponentSystem {
	private:

		struct Impl;
		std::unique_ptr<Impl> impl;
	public:
		EntityComponentSystem();
		~EntityComponentSystem();

		void Init();

		template<typename T>
		inline void InitComponent(T newComponent) {

		}

		void Update();

	};
}