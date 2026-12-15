#include "Systems/ParentChildSystem.h"
#include "Components/ParentChildComponent.h"
#include "Components/TransformComponent.h"

namespace Solar {
	void ParentChildSystem::Update(entt::registry& reg, Solar::TimeManager& time) {
		
		auto view = reg.view<ParentChildComponent, Transform>();

		for (auto& entity : view) {
			auto& pc = view.get<ParentChildComponent>(entity);

			if (view.contains(pc.parent)) {
				auto& trans = view.get<Transform>(entity);
				auto& parentTrans = view.get<Transform>(pc.parent);
				if (pc.inheritTranslation) trans.SetPosition(parentTrans.GetPosition());
				if (pc.inheritScale) trans.SetScale(parentTrans.GetScale());
				if (pc.inheritRotation) trans.SetRotationAngleDegrees(parentTrans.GetRotationAngleDegrees());
			}
		}
	}
}