#include "DemoGame.h"
#include "Engine.h"
#include "GameObject.h"
#include "Component.h"

void Demo::DemoGame::Begin()
{
	Solar::GameObject testObj;
	//testObj.AddComponent<Solar::Transform>();

	testObj.AddComponent<Solar::RenderComponent>();
}

void Demo::DemoGame::Update()
{

}

void Demo::DemoGame::Render()
{

}