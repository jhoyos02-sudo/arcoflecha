#include "pauseState.h"

#include "mainMenuState.h"

PauseState::PauseState(Game* g)
	: MenuState(g)
{
	addBackground(Game::MENU_BACKGROUND);

	addButton(Game::BUTTON_RESUME)->connect([g]() { g->popState(); });
	// TODO (paso 4): guardar y cargar partida con FileDialog
	addButton(Game::BUTTON_MAIN_MENU)->connect([g]() {
		g->popState();                              // quita la pausa
		g->replaceState(new MainMenuState(g));      // sustituye la partida
	});
}

void
PauseState::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE && !event.key.repeat)
		getGame()->popState();
	else
		GameState::handleEvent(event);
}
