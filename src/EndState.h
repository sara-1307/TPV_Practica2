#pragma once
#include "GameState.h"
#include "Button.h"
#include "MainMenuState.h"
class EndState: public GameState
{
private:
public:
	EndState(Game* state,int puntos,int nivel);
	~EndState();
};

