#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

class GameState;

/**
 * Objeto cualquiera del juego que se sabe pintar y actualizar (clase abstracta).
 * Pertenece a un GameState, que es quien lo destruye.
 */
class GameObject
{
protected:
	GameState* game;

public:
	explicit GameObject(GameState* state) : game(state) {}
	virtual ~GameObject() = default;

	virtual void render() const = 0;
	// Devuelve false si el objeto debe ser eliminado
	virtual bool update(float delta) = 0;
};

#endif // GAME_OBJECT_H
