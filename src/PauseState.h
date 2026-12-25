#pragma once
#include "GameState.h"
#include "Button.h"
#include "PlayState.h"
class PauseState : public GameState
{
private:
	PlayState* thisGame;

public:
	PauseState(Game* game,PlayState* thisGame);
	void render() const override;
	~PauseState();

};

