#include "BaseApplication.h"
#include "Engine.h"
#include "entt/entt.hpp"

namespace Solar {

	struct BaseApplication::Impl {
		entt::registry registry;
	};

	BaseApplication::BaseApplication() = default;
	BaseApplication::~BaseApplication() = default;

	void BaseApplication::InitApplication(Engine& engine) {
		impl = std::make_unique<Impl>();
	}
}