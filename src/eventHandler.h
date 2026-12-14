#ifndef EVENT_HANDLER_H
#define EVENT_HANDLER_H

#include <SDL3/SDL.h>

/**
 * Interfaz de los objetos que reaccionan a eventos de la SDL.
 */
class EventHandler
{
public:
	virtual ~EventHandler() = default;
	virtual void handleEvent(const SDL_Event& event) = 0;
};

#endif // EVENT_HANDLER_H
