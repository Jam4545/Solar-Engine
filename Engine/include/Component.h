#pragma once
#include <memory>
#include <string>

#include "SolarTypes.h"

namespace Solar {

	// BASE COMPONENT //
	class GameObject;

	class Component {
	public:
		Component(GameObject* _parentObject) noexcept : parentObject(_parentObject) {}
		virtual void Init() = 0;
		virtual void Update() = 0;
	private:
		friend class GameObject;
		GameObject* parentObject;
	};

	// TRANSFORM COMPONENT //

	class Transform : public Solar::Component {
	private:
		float2 translation = { 0.f,0.f };
		float2 scale = { 1.f, 1.f };
		float rotation = 0.f;
	public:

		void Init() {};
		void Update() {};
	};

	// RENDER COMPONENT //

	class Renderer;

	class RenderComponent : public Component {
	private:
		std::string tex; //File path to texture

	public:
		void Init();
		void Update();
	};
}