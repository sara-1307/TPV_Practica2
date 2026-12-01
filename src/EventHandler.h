#pragma once
#include <SDL3/SDL_events.h>
class EventHandler
{
public:
	EventHandler();
	virtual void handleEvent(const SDL_Event& event)=0;
};

