#include "EndState.h"
EndState::EndState( Game* state)
    : GameState(state)
{
    button = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>(400, 400), 200, 80), this);

    button->connect([this]()
        {
            
            getGame()->popState();
            
        });

    addObject(button);
    addEventListener(button);
}
EndState::~EndState() {
    delete button;

}
