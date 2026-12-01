#pragma once
#include "GameState.h"
#include "Button.h"
#include "PlayState.h"
class PauseState : public GameState
{
private:
	Button* button;
	Button* ExitButton;

public:
	PauseState(Game* game);
	~PauseState();
};

