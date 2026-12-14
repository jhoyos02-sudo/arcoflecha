//
// Tecnología de la Programación de Videojuegos 1
// Facultad de Informática UCM
//

#include <exception>
#include <iostream>
#include <string>

#include <SDL3/SDL.h>

#include "game.h"
#include "gameError.h"

namespace
{
// Informa al usuario de un error irrecuperable
void
reportError(const std::string& message)
{
	std::cerr << message << std::endl;
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", message.c_str(), nullptr);
}
}

int
main(int argc, char* argv[])
{
	try {
		Game game;
		game.run();
	}
	catch (const GameError& error) {
		reportError(error.what());
	}
	catch (const std::exception& error) {
		reportError(error.what());
	}
	catch (...) {
		reportError("Error desconocido");
	}

	return 0;
}
