// CoreGame contains the main loop of the game
#include <Engine.h>
#include <DemoGame.h>
#include <iostream>

int main() {
	Solar::Engine engine;
	engine.Init();
	Demo::DemoGame game;
	return engine.Run(game);
}