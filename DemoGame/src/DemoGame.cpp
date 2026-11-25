#include "Engine.h"
#include "DemoGame.h"
#include "GameObject.h"
#include "Component.h"
#include "ObjectComponentSystem.h"

void Demo::DemoGame::Begin(Solar::Engine& engine)
{
	auto& testObj = engine.GetOCS().CreateGameObject();

	testObj.AddComponent<Solar::Transform>();
	testObj.AddComponent<Solar::RenderComponent>(engine.GetRenderer());
}

void Demo::DemoGame::Update(Solar::Engine& engine)
{
	
}

void Demo::DemoGame::Render(Solar::Engine& engine)
{

}