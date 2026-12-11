
#include "GameObject.h"

//GameObject::GameObject(Game* game)
//{
//	this->game = game; 
//}
GameObject::GameObject(GameState* game)
{
	this->state = game;
}

void GameObject::removeFromScene() {}
