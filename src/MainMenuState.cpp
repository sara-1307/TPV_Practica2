#include "MainMenuState.h"
MainMenuState::MainMenuState( GameState* state)
    : GameState(state->getGame())
{
    Button* button = new Button( getGame()->getTexture(Game::NUEVAPARTIDA), Rectangle(Point2D<>(400, 400), 200, 80),this  );

    button->connect([this]()
        {
            getGame()->replaceState(new PlayState(getGame()));
        });

    addObject(button);
    addEventListener(button);
}
