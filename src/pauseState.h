#ifndef PAUSE_STATE_H
#define PAUSE_STATE_H

#include "menuState.h"

class PlayState;

/// Menú de pausa: reanudar, guardar/cargar y volver al menú principal
class PauseState : public MenuState
{
	PlayState* playState;

public:
	PauseState(Game* g, PlayState* currentPlayState);

	// Esc también reanuda la partida
	void handleEvent(const SDL_Event& event) override;
};

#endif // PAUSE_STATE_H
