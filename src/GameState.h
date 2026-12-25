#pragma once
#include <list>
using std::list;
#include <SDL3/SDL_events.h>
#include "GameObject.h"

#include "EventHandler.h"
class Game;
class GameState
{

protected:
	Game* tex;
	list <GameObject*> gameObjectList;
	list<EventHandler*> eventHandlerList;


public:

	GameState(Game* game);
	virtual ~GameState();
	virtual void render() const;
	virtual bool update(float delta);
	virtual void handleEvent(const SDL_Event&);
	virtual void addEventListener(EventHandler* obj);
	virtual void addObject(GameObject* obj);
	Game* getGame() const;
	virtual void removeEventListener(EventHandler* obj);


};

