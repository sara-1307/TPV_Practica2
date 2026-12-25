#include "GameState.h"
#include "game.h"
Game* GameState::getGame() const {
	return this->tex;
}
GameState::~GameState(){
	list<GameObject*>::iterator it = this->gameObjectList.begin();
	while (it != this->gameObjectList.end())
	{
		delete* it;
		it = this->gameObjectList.erase(it);
	}
}
 void GameState::addObject(GameObject* obj)
{
	 gameObjectList.push_back(obj);
}
 void GameState::addEventListener(EventHandler* obj)
 {
	 eventHandlerList.push_back(obj);
 }
 bool GameState::update(float delta)
 {
	 auto it = gameObjectList.begin();
	 bool erase = false;
	 while (it != gameObjectList.end())
	 {
		 if (!(*it)->update(delta))
		 {
			 
			 delete* it;
			 it = gameObjectList.erase(it);
			 erase = true;
			
		 }
		 else
		 {
			 it++;
		 }
	 }
	 return erase; 
 }
 void GameState::render()  const
 {
	 for (auto it = gameObjectList.begin(); it != gameObjectList.end(); ++it)
	 {
		 (*it)->render();
	 }
 }
 GameState::GameState(Game* game)
 {
	 this-> tex = game; 
 }
 void GameState::handleEvent(const SDL_Event& event)
 {
	 for (auto it = eventHandlerList.begin(); it != eventHandlerList.end(); ++it)
	 {
		 (*it)->handleEvent(event);
	 }
 }
 void GameState::removeEventListener(EventHandler* obj)
 {
	 eventHandlerList.remove(obj);
 }


