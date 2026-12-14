#include "endState.h"

#include "mainMenuState.h"

EndState::EndState(Game* g, int reachedLevel, int finalScore)
	: MenuState(g), level(reachedLevel), score(finalScore)
{
	addBackground(Game::MENU_BACKGROUND);

	// TODO: mostrar level y score (p. ej. con las texturas de dígitos)
	addButton(Game::BUTTON_MAIN_MENU)->connect([g]() { g->replaceState(new MainMenuState(g)); });
	addButton(Game::BUTTON_EXIT)->connect([g]() { g->quit(); });
}
