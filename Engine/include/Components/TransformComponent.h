#pragma once
#include <memory>
#include <string>
#include <box2d/box2d.h>

#include "Component.h"
#include "SolarTypes.h"
#include "ObjectComponentSystem.h"

#define deg2rad 0.01745329251
#define rad2deg 57.2957795131

// TRANSFORM COMPONENT //
namespace Solar {
	struct Transform : public BaseComponent {
	private:
		float2 translation = { 0.f,0.f };	// Local location in pixels
		float2 scale = { 100.f, 100.f }; // Local size in pixels
		float2 rotation = { 1.f, 0.f }; // Rotation as a float2 (x = cos, y = sin)

		b2BodyId* bodyId;
		bool boundToB2Body = false;
		bool colliderInheritsFromShape = false;

	public:
		inline void BindToB2Body(b2BodyId* _bodyId) { // If bound, setting transform position and rotation will also affect the collider component, keep unbound if you want full control over the collider
			bodyId = _bodyId; 
			boundToB2Body = true; 
			b2Body_SetTransform(*bodyId, b2Pos(translation.x, translation.y), b2Rot(rotation.x, rotation.y));
		}; // Binds the transfrom to a box2d body
		inline void UnbindB2Body() { boundToB2Body = false; };

		inline void SetColliderShapeInheritence(bool x) { // If true, automatically sets collider equal to the size of this object
			colliderInheritsFromShape = x;
		}

		inline void SetPosition(float2 newPos) {
			translation = newPos;
			if(boundToB2Body) b2Body_SetTransform(*bodyId, b2Pos(translation.x, translation.y), b2Rot(rotation.x, rotation.y));
		};

		inline void Move(float2 move) { // Moves the position by the given amount (This is not affected by physics and will override colliders, use b2Body_SetLinearVelocity() for a physical move
			translation += move;
			if(boundToB2Body) b2Body_SetTransform(*bodyId, b2Pos(translation.x, translation.y), b2Rot(rotation.x, rotation.y));
		}

		inline void SetScale(float2 newScale) {
			scale = newScale;
		};

		inline void SetRotation(float2 newRotation) {
			rotation = newRotation;
			if (boundToB2Body) b2Body_SetTransform(*bodyId, b2Pos(translation.x, translation.y), b2Rot(rotation.x, rotation.y));
		}

		inline float2 GetPosition() { return translation; };
		inline float2 GetScale() { return scale; };
		inline float2 GetRotation() { return rotation; };

		inline void SetRotationAngleDegrees(float angle) { // Sets rotation to angle in radians
			SetRotation(float2(cos(angle * deg2rad), sin(angle * deg2rad)));
		};

		inline void SetRotationAngleRadians(float angle) { // Sets rotation to angle in radians
			SetRotation(float2(cos(angle), sin(angle)));
		};

		inline float GetRotationAngleDegrees() {
			auto x = atan2(rotation.y, rotation.x) * rad2deg;
			return x;
		};

		inline float GetRotationAngleRadians() {
			auto x = atan2(rotation.y, rotation.x);
			return x;
		};

		friend class PhysicsSystem;
		Transform() = default;
	};
}

