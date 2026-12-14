#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <list>

#include <SDL3/SDL.h>

#include "eventHandler.h"
#include "gameObject.h"

class Game;

/**
 * Raíz de la jerarquía de estados del juego. Es dueño de sus objetos
 * (los destruye al eliminarlos o al destruirse él) y reparte los eventos
 * entre sus oyentes registrados (que no son suyos).
 */
class GameState
{
	Game* game;
	std::list<GameObject*> gameObjects;
	std::list<EventHandler*> eventHandlers;

protected:
	// Destruye todos los objetos del estado
	void clearObjects();

public:
	explicit GameState(Game* g) : game(g) {}
	virtual ~GameState();

	GameState(const GameState&) = delete;
	GameState& operator=(const GameState&) = delete;

	virtual void update(float delta);
	virtual void render() const;
	virtual void handleEvent(const SDL_Event& event);

	void addObject(GameObject* object);
	void addEventListener(EventHandler* listener);

	Game* getGame() const { return game; }
};

#endif // GAME_STATE_H
