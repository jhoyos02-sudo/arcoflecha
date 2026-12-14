#include "mainMenuState.h"

#include "playState.h"

MainMenuState::MainMenuState(Game* g)
	: MenuState(g)
{
	addBackground(Game::MENU_BACKGROUND);

	addButton(Game::BUTTON_NEW_GAME)->connect([g]() { g->replaceState(new PlayState(g)); });
	// TODO (paso 4): botón de cargar partida con FileDialog
	addButton(Game::BUTTON_EXIT)->connect([g]() { g->quit(); });
}
