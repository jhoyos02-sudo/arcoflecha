#ifndef ARROW_H
#define ARROW_H

#include "rectangle.h"
#include "vector2D.h"
#include "game.h"

class Game;
class Texture;

class Arrow 
{
private:
	Game* game;
	Rectangle hitbox;
	Vector2D<float> velocidad;
	Texture* textura;

public:
	Arrow(Game* g, Rectangle hit, Vector2D<float> vel, Texture* text);
	void render() const;
	bool update(float delta);

};

#endif // ARROW_H
