#pragma once
#include <memory>
#include <string>

#include "SolarTypes.h"
#include "ObjectComponentSystem.h"


namespace entt {
	enum class entity : std::uint32_t;
}

namespace Solar {
	// BASE COMPONENT //
	class Component {
	public:
		Component(entt::entity);
		~Component();
		virtual void Update() = 0;

	protected:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};

	// TRANSFORM COMPONENT //

	class Transform : public Solar::Component {
	public:
		float2 translation = { 0.f,0.f };	// Location in pixels
		float2 scale = { 100.f, 100.f }; // Size in pixels
		float rotation = 0.f;

		Transform(entt::entity _parentObject);
		void Update() {};
	};

	// RENDER COMPONENT //

	class Renderer;

	class RenderComponent : public Component {
	private:
		std::string tex; //File path to texture
		std::shared_ptr<Renderer> renderer;
	public:
		RenderComponent(entt::entity _parentObject, Renderer& _renderer);
		void Update();
	};
}