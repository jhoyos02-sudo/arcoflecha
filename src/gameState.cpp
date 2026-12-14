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
	auto it = gameObjects.begin();
	while (it != gameObjects.end()) {
		auto current = it++; // los objetos pueden añadir otros durante su update
		if (!(*current)->update(delta)) {
			GameObject* dead = *current;
			gameObjects.erase(current);
			delete dead;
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
