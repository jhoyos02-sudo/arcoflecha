#include "bow.h"

#include "game.h"
#include "playState.h"

Bow::Bow(PlayState* state, const Rectangle& h, Texture* text, int arrows)
	: SceneObject(state, h, text), direction(0, 0), armed(false), numArrows(arrows)
{
}

void
Bow::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN)
		keyPressed(event.key.key);
	else if (event.type == SDL_EVENT_KEY_UP)
		keyReleased(event.key.key);
}

void
Bow::keyPressed(SDL_Keycode key)
{
	switch (key) {
	case SDLK_UP:
		direction = Vector2D<float>(0, -1);
		break;
	case SDLK_DOWN:
		direction = Vector2D<float>(0, 1);
		break;
	case SDLK_LEFT:
		if (numArrows > 0) armed = true;
		break;
	case SDLK_RIGHT:
		if (armed) shoot();
		break;
	default:
		break;
	}
}

void
Bow::keyReleased(SDL_Keycode key)
{
	// Solo se frena si se suelta la tecla de la dirección actual
	const float dy = direction.getY();
	if ((key == SDLK_UP && dy < 0) || (key == SDLK_DOWN && dy > 0))
		stop();
}

void
Bow::shoot()
{
	armed = false;
	--numArrows;
	getState()->shootArrow(hitbox);
}

void
Bow::stop()
{
	direction = Vector2D<float>(0, 0);
}

void
Bow::render() const
{
	textura->renderFrame(hitbox.to_sdl(), 0, armed ? 0 : 1);
}

bool
Bow::update(float delta)
{
	const Rectangle next = hitbox.moved(direction * (SPEED * delta));
	const float top = next.getTopLeftCorner().getY();

	// No se sale de la ventana
	if (top >= 0 && top + next.getHeight() <= Game::WINDOW_HEIGHT)
		hitbox = next;

	return true;
}
