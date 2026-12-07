#pragma once
#include <memory>
#include <string>

#include "SolarTypes.h"
#include "ObjectComponentSystem.h"

namespace Solar {

	// BASE COMPONENT //
	class GameObject;

	class Component {
	public:
		Component(GameObject* _parentObject) : parentObject(_parentObject) {}
		virtual void Init() = 0;
		virtual void Update() = 0;

	protected:
		GameObject* parentObject;
	};

	// TRANSFORM COMPONENT //

	class Transform : public Solar::Component {
	public:
		float2 translation = { 0.f,0.f };	// Location in pixels
		float2 scale = { 100.f, 100.f }; // Size in pixels
		float rotation = 0.f;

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