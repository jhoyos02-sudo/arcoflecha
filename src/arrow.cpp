#include "arrow.h"

#include "game.h"
#include "playState.h"

Arrow::Arrow(PlayState* state, const Rectangle& h, const Vector2D<float>& vel, Texture* text)
	: mobileObject(state, h, vel, text)
{
}

Rectangle
Arrow::getTip() const
{
	const float tipWidth = hitbox.getWidth() * TIP_FRACTION;
	const Point2D<> corner = hitbox.getTopLeftCorner();

	return Rectangle(Point2D<>(corner.getX() + hitbox.getWidth() - tipWidth, corner.getY()),
	                 tipWidth, hitbox.getHeight());
}

bool
Arrow::update(float delta)
{
	mobileObject::update(delta);

	getState()->checkCollision(getTip());

	// Desaparece al salir por el extremo derecho
	return hitbox.getTopLeftCorner().getX() <= Game::WINDOW_WIDTH;
}
