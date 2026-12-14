#include "sceneObject.h"

#include "playState.h"

SceneObject::SceneObject(PlayState* state, const Rectangle& h, Texture* text)
	: GameObject(state), hitbox(h), textura(text)
{
}

SceneObject::~SceneObject()
{
	// PlayState destruye sus objetos en su propio destructor, cuando su
	// lista de la escena todavía existe, para que esto sea seguro
	if (inScene)
		getState()->removeObject(sceneIterator);
}

PlayState*
SceneObject::getState() const
{
	return static_cast<PlayState*>(game);
}

void
SceneObject::setListIterator(SceneIterator it)
{
	sceneIterator = it;
	inScene = true;
}

void
SceneObject::render() const
{
	textura->render(hitbox.to_sdl());
}

bool
SceneObject::update(float)
{
	return true;
}

bool
SceneObject::hit(const Rectangle&)
{
	return false;
}
