#pragma once
#include "GameState.h"
#include "Button.h"
#include "MainMenuState.h"
class EndState: public GameState
{
private:
	Button* button;
public:
	EndState(Game* state);
	~EndState();
};

