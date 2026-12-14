#ifndef END_STATE_H
#define END_STATE_H

#include "menuState.h"

class EndState : public MenuState
{
	int level;
	int score;

public:
	EndState(Game* g, int reachedLevel, int finalScore);

	void render() const override;
};

#endif // END_STATE_H
