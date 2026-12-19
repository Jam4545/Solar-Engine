#include "Systems/DeletionPlaneSystem.h"

void DeletionPlaneSystem::Update(entt::registry& reg) {
	auto view = reg.view<Solar::Transform, DeletionPlaneComponent>();
	for (auto& ent : view) {
		auto& transComp = view.get<Solar::Transform>(ent);
		auto& deleteComp = view.get<DeletionPlaneComponent>(ent);

		if (transComp.GetPosition().y > deleteComp.deleteHeight) {
			Engine::GetECS().DestroyGameObject(ent);
			std::cout << "Ball deleted!\n";
		}
	}
}