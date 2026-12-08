#pragma once
#include "GameState.h"
#include "Button.h"
#include "PlayState.h"
class MainMenuState : public GameState
{
private:
    Button* StartButton;
    Button* LoadButton;
    Button* ExitButton;
    Button* BackGround;
public:
    MainMenuState(Game* game);
    ~MainMenuState();
};
