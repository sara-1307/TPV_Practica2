#include "EndState.h"
EndState::EndState( Game* state)
    : GameState(state)
{
    Button* button = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>(400, 400), 200, 80), this);

    button->connect([this]()
        {
           getGame()->replaceState(new MainMenuState(this->getGame()));
            
        });

    addObject(button);
    addEventListener(button);
}
