#pragma once
#include <vector>
#include <memory>

namespace Solar {

	class Component;

	class GameObject {
	public:
		GameObject() = default;
		~GameObject() = default;

		template<class T, class... Args>
		inline T* AddComponent(Args&&... args)
		{
			std::unique_ptr<T> uP = std::make_unique<T>(this, std::forward<Args>(args)...);
			T* p = uP.get();
			components.push_back(std::move(uP));
			return p;
		}

		template<class T>
		inline T* GetComponent() {
			for (auto& component : components) {
				auto* result = dynamic_cast<T*>(component.get());
				if (result) {
					return result;
				}
			}
			return nullptr; 
		}
		
		std::vector<std::unique_ptr<Component>>& GetComponents() { return components; };

	private:
		std::vector<std::unique_ptr<Component>> components;
	};
}