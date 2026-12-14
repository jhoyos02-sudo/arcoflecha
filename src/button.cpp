#include "button.h"

Button::Button(GameState* state, Texture* tex, const Rectangle& zone)
	: Label(state, tex, zone)
{
}

void
Button::connect(Callback callback)
{
	callbacks.push_back(std::move(callback));
}

void
Button::emit()
{
	for (const Callback& callback : callbacks)
		callback();
}

void
Button::render() const
{
	getTexture()->render(getArea().to_sdl(), hovered ? HOVER_COLOR : NORMAL_COLOR);
}

void
Button::handleEvent(const SDL_Event& event)
{
	switch (event.type) {
	case SDL_EVENT_MOUSE_MOTION:
		hovered = getArea().isInside(Point2D<>(event.motion.x, event.motion.y));
		break;
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
		if (event.button.button == SDL_BUTTON_LEFT &&
		    getArea().isInside(Point2D<>(event.button.x, event.button.y)))
			emit();
		break;
	default:
		break;
	}
}
