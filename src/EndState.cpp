#include "EndState.h"
EndState::EndState( GameState* state)
    : GameState(state->getGame())
{
    Button* button = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>(400, 400), 200, 80), this);

    button->connect([this]()
        {
            getGame()->replaceState(new MainMenuState(this));
        });

    addObject(button);
    addEventListener(button);
}
