#pragma once
#include "GameState.h"
#include "Button.h"
#include "PlayState.h"
class PauseState : public GameState
{
private:
	PlayState* thisGame;
	Button* Load;
	Button* Save;
	Button* button;
	Button* ExitButton;

public:
	PauseState(Game* game,PlayState* thisGame);
	void render() const override;
	~PauseState();
};

