#ifndef END_STATE_H
#define END_STATE_H

#include "gameState.h"

class EndState : public GameState
{
	int level;
	int score;

public:
	EndState(Game* g, int reachedLevel, int finalScore);

	void render() const override;
};

#endif // END_STATE_H
