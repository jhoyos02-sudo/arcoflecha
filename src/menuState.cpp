#include "menuState.h"

void
MenuState::addBackground(Game::TextureName texture)
{
	addObject(new Label(this, getGame()->getTexture(texture),
						Rectangle(Point2D<>(0, 0), Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT)));
}

void
MenuState::addImage(Game::TextureName texture, float x, float y)
{
	Texture* image = getGame()->getTexture(texture);
	addObject(new Label(this, image,
						Rectangle(Point2D<>(x, y), image->getFrameWidth(), image->getFrameHeight())));
}

Button*
MenuState::addButton(Game::TextureName texture)
{
	Texture* tex = getGame()->getTexture(texture);
	const float width = tex->getFrameWidth();
	const float height = tex->getFrameHeight();

	Button* button = new Button(this, tex,
		Rectangle(Point2D<>((Game::WINDOW_WIDTH - width) / 2, nextButtonY), width, height));
	nextButtonY += height + BUTTON_GAP;

	addObject(button);
	addEventListener(button);
	return button;
}
