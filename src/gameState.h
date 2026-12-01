#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <list>
#include "gameObject.h"
#include "eventHandler.h"
#include "game.h"

class GameState {
protected:
	Game* game;
	std::list<GameObject*> listaObjetos;
	std::list<EventHandler*> listaEventos;
	int nivel;

public:

	virtual void render() const;
	virtual void update(float delta);
	virtual void handleEvent(const SDL_Event& evento);
	Game* getGame() const { return game; };

	virtual ~GameState() = default;
	virtual void onEnter() = 0; // se llama al cargar el estado
};







#endif // GAME_STATE_H
