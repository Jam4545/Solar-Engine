// CoreGame contains the main loop of the game (Set this as current document for cmake)
#include <Engine.h>
#include <DemoApp.h>
#include <iostream>

int main() {
	Solar::Engine engine;
	engine.Init();
	Demo::DemoApp game;
	game.InitApplication();
	return engine.Run(game);
}