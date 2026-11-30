#ifndef EVENT_HANDLER_H
#define EVENT_HANDLER_H

#include <SDL3/SDL.h>

class EventHandler{
public:
	virtual void handleEvent(const SLD_Event& event) = 0;
};










#endif // EVENT_HANDLER_H
