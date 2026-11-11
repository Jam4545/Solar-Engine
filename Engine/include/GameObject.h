#pragma once
#include <vector>

namespace Solar {

	class Component;

	class GameObject {
	public:
		GameObject() = default;
		~GameObject() = default;
	private:
		std::vector<Component> components;
	};
}