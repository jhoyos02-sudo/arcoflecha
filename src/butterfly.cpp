#include "butterfly.h"

#include "game.h"
#include "playState.h"

Butterfly::Butterfly(PlayState* state, const Rectangle& h, const Vector2D<float>& vel, int dir, Texture* text)
	: mobileObject(state, h, vel, text), random(std::random_device()()),
	  direccion(dir), muerto(false), frame(0)
{
}

bool
Butterfly::hit(const Rectangle& obj)
{
	if (muerto || !hitbox.hasIntersection(obj))
		return false;

	muerto = true;
	getState()->addScore(-PlayState::BUTTERFLY_PENALTY);
	return true;
}

void
Butterfly::render() const
{
	textura->renderFrame(hitbox.to_sdl(), direccion, frame);
}

bool
Butterfly::update(float delta)
{
	mobileObject::update(delta * SPEED_FACTOR);

	if (muerto) {
		velocidad = Vector2D<float>(0, 2);
		return hitbox.getTopLeftCorner().getY() + hitbox.getHeight() <= Game::WINDOW_HEIGHT;
	}

	if (hitbox.getTopLeftCorner().getY() < 0)
		velocidad = Vector2D<float>(velocidad.getX(), 1);

	if (hitbox.getTopLeftCorner().getY() + hitbox.getHeight() > Game::WINDOW_HEIGHT)
		velocidad = Vector2D<float>(velocidad.getX(), -1);

	if (hitbox.getTopLeftCorner().getX() < 0) {
		velocidad = Vector2D<float>(1, velocidad.getY());
		direccion = 3;
		frame = 0;
	}

	if (hitbox.getTopLeftCorner().getX() + hitbox.getWidth() > Game::WINDOW_WIDTH) {
		velocidad = Vector2D<float>(-1, velocidad.getY());
		direccion = 2;
		frame = 0;
	}

	// Cambio aleatorio de dirección (5 % por ciclo)
	if (std::uniform_int_distribution<int>(0, 99)(random) < 5) {
		direccion = 3 - (direccion % 2);
		velocidad = Vector2D<float>((direccion == 2) ? -1 : 1, velocidad.getY());
	}

	frame = (frame + 1) % 10;
	finGiro();

	return true;
}

void
Butterfly::finGiro()
{
	if (direccion == 2 && frame == 9)
		direccion = 0;
	else if (direccion == 3 && frame == 9)
		direccion = 1;
}
