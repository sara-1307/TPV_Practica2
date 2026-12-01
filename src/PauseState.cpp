#include "PauseState.h"

PauseState::PauseState(GameState* state)
    : GameState(state->getGame())
{
    Button* button = new Button(getGame()->getTexture(Game::CONTINUAR), Rectangle(Point2D<>(400, 400), 200, 80), this);

    button->connect([this]()
        {
            getGame()->replaceState(new PlayState(getGame()));
        });

    addObject(button);
    addEventListener(button);
}
