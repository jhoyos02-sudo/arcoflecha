#ifndef PAUSE_STATE_H
#define PAUSE_STATE_H

#include "gameState.h"

class PlayState;

class PauseState : public GameState
{
	PlayState* playState;

public:
	PauseState(Game* g, PlayState* currentPlayState);

	void handleEvent(const SDL_Event& event) override;
};

#endif // PAUSE_STATE_H
