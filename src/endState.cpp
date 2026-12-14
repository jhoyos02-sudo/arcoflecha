#include "endState.h"

#include <utility>

#include "button.h"
#include "game.h"
#include "label.h"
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
	: GameState(g), level(reachedLevel), score(finalScore)
{
	addObject(new Label(this, g->getTexture(Game::MENU_BACKGROUND),
						Rectangle(Point2D<>(0, 0), Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT)));

	for (const auto& [textureName, y] : { std::pair{ Game::LEVEL_LABEL, 530.0f },
										 std::pair{ Game::SCORE_LABEL, 600.0f } }) {
		Texture* texture = g->getTexture(textureName);
		addObject(new Label(this, texture,
						   Rectangle(Point2D<>(450, y), texture->getFrameWidth(), texture->getFrameHeight())));
	}

	float buttonY = 300;
	for (Game::TextureName textureName : { Game::BUTTON_MAIN_MENU, Game::BUTTON_EXIT }) {
		Texture* texture = g->getTexture(textureName);
		const float width = texture->getFrameWidth();
		const float height = texture->getFrameHeight();
		Button* button = new Button(this, texture,
			Rectangle(Point2D<>((Game::WINDOW_WIDTH - width) / 2, buttonY), width, height));
		buttonY += height + 30;
		addObject(button);
		addEventListener(button);
		if (textureName == Game::BUTTON_MAIN_MENU)
			button->connect([g]() { g->replaceState(new MainMenuState(g)); });
		else
			button->connect([g]() { g->quit(); });
	}
}

void
EndState::render() const
{
	GameState::render();
	renderNumber(getGame(), level, 750, 530);
	renderNumber(getGame(), score, 750, 600);
}
