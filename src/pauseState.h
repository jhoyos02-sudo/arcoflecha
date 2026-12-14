#ifndef PAUSE_STATE_H
#define PAUSE_STATE_H

#include "menuState.h"

/// Menú de pausa: reanudar y volver al menú principal (guardar/cargar: paso 4)
class PauseState : public MenuState
{
public:
	explicit PauseState(Game* g);

	// Esc también reanuda la partida
	void handleEvent(const SDL_Event& event) override;
};

#endif // PAUSE_STATE_H
