#pragma once
#include <memory>

namespace Solar {

	class GameObject;

	class Component {
	private:
		GameObject* parentObject;
	public:
		Component(GameObject* _parentObject) { parentObject = _parentObject; };
		virtual void Init() = 0;
		virtual void Update() = 0;
	};
}