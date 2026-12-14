#include "endState.h"

#include "game.h"
#include "mainMenuState.h"

namespace
{
void
renderNumber(Game* game, int number, float right, float y)
{
	Texture* digits = game->getTexture(Game::DIGITS);
	const float width = digits->getFrameWidth();
	const float height = digits->getFrameHeight();

	do {
		digits->renderFrame(Rectangle(Point2D<>(right - width, y), width, height).to_sdl(),
							0, number % 10);
		number /= 10;
		right -= width;
	} while (number > 0);
}
}

EndState::EndState(Game* g, int reachedLevel, int finalScore)
	: MenuState(g), level(reachedLevel), score(finalScore)
{
	addBackground(Game::MENU_BACKGROUND);
	addImage(Game::LEVEL_LABEL, 450, 530);
	addImage(Game::SCORE_LABEL, 450, 600);
	addButton(Game::BUTTON_MAIN_MENU)->connect([g]() { g->replaceState(new MainMenuState(g)); });
	addButton(Game::BUTTON_EXIT)->connect([g]() { g->quit(); });
}

void
EndState::render() const
{
	MenuState::render();
	renderNumber(getGame(), level, 750, 530);
	renderNumber(getGame(), score, 750, 600);
}
