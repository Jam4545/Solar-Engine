#pragma once
#include <memory>
#include <string>

#include "Component.h"
#include "SolarTypes.h"
#include "ObjectComponentSystem.h"

namespace Solar {
	struct ParentChildComponent : public BaseComponent {
		ParentChildComponent() = default;
		ParentChildComponent(entt::entity _parent) : parent(_parent) {};
		entt::entity parent;
		bool inheritTranslation = false;
		bool inheritScale = false;
		bool inheritRotation = false;

		inline void SetInheritAll(bool tf) {
			inheritTranslation = tf;
			inheritScale = tf;
			inheritRotation = tf;
		}
	};
}