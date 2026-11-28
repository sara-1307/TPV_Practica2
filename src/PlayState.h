#pragma once

#include "rectangle.h"
#include "GameState.h"
#include "SceneObject.h"
class PlayState : public GameState
{
protected:

	list <SceneObject*> sceneobject; 
public: 
	bool checkCollision(const Rectangle& rect);
};

