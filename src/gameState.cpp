#include "gameState.h"

GameState::~GameState()
{
	clearObjects();
}

void
GameState::clearObjects()
{
	for (GameObject* object : gameObjects)
		delete object;
	gameObjects.clear();
}

void
GameState::update(float delta)
{
	for (std::list<GameObject*>::iterator it = gameObjects.begin(); it != gameObjects.end();) {
		GameObject* object = *it;
		if (object->update(delta)) {
			++it;
		}
		else {
			it = gameObjects.erase(it);
			delete object;
		}
	}
}

void
GameState::render() const
{
	for (const GameObject* object : gameObjects)
		object->render();
}

void
GameState::handleEvent(const SDL_Event& event)
{
	for (EventHandler* handler : eventHandlers)
		handler->handleEvent(event);
}

void
GameState::addObject(GameObject* object)
{
	gameObjects.push_back(object);
}

void
GameState::addEventListener(EventHandler* listener)
{
	eventHandlers.push_back(listener);
}
