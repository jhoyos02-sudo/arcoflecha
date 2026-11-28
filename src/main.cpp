//
// Tecnología de la Programación de Videojuegos 1
// Facultad de Informática UCM
//
// Plantilla de proyecto con SDL
//

#include "game.h"
#include <iostream>
#include <fstream>

int main(int argc, char* argv[])
{
	try {
		Game game;
		game.loadLevel(1);
		game.run();
	}

	catch (const std::exception& stdError) {
		std::cout << stdError.what() << std::endl;
	}

	catch (FileNotFoundError& fileError) {
		std::cout << fileError.what() << std::endl;
	}

	catch (FileFormatError& formatError) {
		std::cout << formatError.what() << std::endl;
	}

	catch (SDLError& sdlError) {
		std::cout << sdlError.what() << std::endl;
	}

	catch (...) {
		std::cout << "Error desconocido" << std::endl;
	}

	return 0;
}
