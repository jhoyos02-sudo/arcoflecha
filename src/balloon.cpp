#include "balloon.h"

#include "playState.h"

Balloon::Balloon(PlayState* state, const Rectangle& h, const Vector2D<float>& vel, int c, Texture* text)
	: mobileObject(state, h, vel, text), color(c), explotado(false), frame(0), animationTimer(0)
{
}

bool
Balloon::hit(const Rectangle& obj)
{
	if (explotado || !hitbox.hasIntersection(obj))
		return false;

	explotado = true;
	getState()->addScore(PlayState::BALLOON_POINTS);
	getState()->spawnReward(hitbox);
	return true;
}

void
Balloon::render() const
{
	textura->renderFrame(hitbox.to_sdl(), color, frame);
}

bool
Balloon::update(float delta)
{
	mobileObject::update(delta);

	if (explotado) {
		velocidad = Vector2D<float>(0, 0);
		animationTimer += delta;

		if (animationTimer >= ANIMATION_PERIOD) {
			animationTimer -= ANIMATION_PERIOD;
			if (++frame >= EXPLOSION_FRAMES)
				return false;
		}
	}

	// Desaparece al salir por el borde superior
	return hitbox.getTopLeftCorner().getY() + hitbox.getHeight() >= 0;
}
