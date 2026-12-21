#pragma once

#include "Engine.h"

using Solar::Engine;
using entt::entity;
using entt::registry;

#include "BaseApplication.h"
#include "Scene.h"
#include "SolarTypes.h"

#include "Components/Component.h"
#include "Components/TransformComponent.h"
#include "Components/RenderComponent.h"
#include "Components/ParentChildComponent.h"
#include "Components/ColliderComponent.h"

#include "Renderer.h"
#include "ObjectComponentSystem.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"

#include "Systems/System.h"
#include "Systems/RenderSystem.h"

#include <iostream>
#include <memory>
#include <vector>
#include <string>

#include <entt/entt.hpp>
#include <imgui.h>