#include "mainMenuState.h"

#include <exception>

#include <SDL3/SDL.h>

#include "fileDialog.h"
#include "game.h"
#include "playState.h"

MainMenuState::MainMenuState(Game* g)
	: MenuState(g)
{
	addBackground(Game::MENU_BACKGROUND);

	addButton(Game::BUTTON_NEW_GAME)->connect([g]() { g->replaceState(new PlayState(g)); });
	addButton(Game::BUTTON_LOAD_GAME)->connect([this, g]() {
		FileDialog* dialog = new FileDialog(this);
		dialog->addFilter("Partidas de Arco y Flecha", "*.save");
		addObject(dialog);
		dialog->openFile([g](std::string path) {
			try {
				g->replaceState(PlayState::loadFromFile(g, path));
			}
			catch (const std::exception& error) {
				SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error al cargar", error.what(), g->getWindow());
			}
		});
	});
	addButton(Game::BUTTON_EXIT)->connect([g]() { g->quit(); });
}
