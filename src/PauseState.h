#pragma once
#include "GameState.h"
#include "Button.h"
#include "PlayState.h"
class PauseState : public GameState
{
public:
	PauseState(GameState* state);
};

