#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

#include "texture.h"

class Game;

class GameObject
{
protected:
	Game* game;
	Texture* textura;
public:
	GameObject(Game* g, Texture* text) : game(g), textura(text) {}

	virtual void render() const = 0;
	virtual bool update(float delta) = 0;
};

#endif // GAME_OBJECT_H

