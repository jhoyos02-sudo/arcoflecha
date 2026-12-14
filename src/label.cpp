#include "label.h"

Label::Label(GameState* state, Texture* tex, const Rectangle& zone)
	: GameObject(state), texture(tex), area(zone)
{
}

void
Label::render() const
{
	texture->render(area.to_sdl());
}
