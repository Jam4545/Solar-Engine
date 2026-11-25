#pragma once
#include <memory>
#include <string>

#include "SolarTypes.h"

namespace Solar {

	// BASE COMPONENT //
	class GameObject;

	class Component {
	public:
		Component(GameObject* _parentObject) : parentObject(_parentObject) {}
		virtual void Init() = 0;
		virtual void Update() = 0;

	private:
		GameObject* parentObject;
	};

	// TRANSFORM COMPONENT //

	class Transform : public Solar::Component {
	private:
		float2 translation = { 0.f,0.f };
		float2 scale = { 1.f, 1.f };
		float rotation = 0.f;
	public:

		Transform(GameObject* _parentObject) : Component( _parentObject ) {}
		void Init() {};
		void Update() {};
	};

	// RENDER COMPONENT //

	class Renderer;

	class RenderComponent : public Component {
	private:
		std::string tex; //File path to texture
		std::shared_ptr<Renderer> renderer;
	public:
		RenderComponent(GameObject* _parentObject, Renderer& _renderer);
		void Init();
		void Update();
	};
}