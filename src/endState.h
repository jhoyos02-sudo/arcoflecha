#ifndef END_STATE_H
#define END_STATE_H

#include "menuState.h"

/// Menú de fin de partida (nivel alcanzado y puntuación; volver al menú o salir)
class EndState : public MenuState
{
	int level;
	int score;

public:
	EndState(Game* g, int reachedLevel, int finalScore);

	void render() const override;
};

#endif // END_STATE_H
