// CoreGame contains the main loop of the game (Set this as current document for cmake)
#include <Engine.h>
#include <DemoGame.h>
#include <iostream>

int main() {
	Solar::Engine engine;
	engine.Init();
	Demo::DemoGame game;
	game.InitApplication(engine);
	return engine.Run(game);
}