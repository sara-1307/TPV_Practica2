#include "PlayState.h"
bool PlayState::checkCollision(const Rectangle& rect)
{


	auto it = sceneobject.begin();

	while (it != sceneobject.end() && !((*it)->hit(rect))) //Recorro hasta encontrar un globo con el que choque 
	{

		it++;
	}
	if (it != sceneobject.end())
	{

		return true;
	}
	return false;
}
