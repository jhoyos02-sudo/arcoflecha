#include "gameState.h"

void
GameState::render() const {
	for (GameObject* objeto : gameObjects)
		objeto->render();
}

void
GameState::handleEvent(const SDL_EVENT& evento) {
	for (EventHandler* handler : eventHandlers)
		handler->handlerEvent(event);
}
