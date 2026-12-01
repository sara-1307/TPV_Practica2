#include "PauseState.h"
#include "game.h"

PauseState::PauseState(Game* game) : GameState(game)
{
    Game* aux = game;
    this->button = new Button(aux->getTexture(Game::CONTINUAR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2)-100, Game::WINDOW_HEIGHT / 2), 200, 80), this);

    this->button->connect([this]()
        {
            this->getGame()->popState();
        });

    addObject(this->button);
    addEventListener(this->button);

    //Exit button
    this->ExitButton = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 50), 73, 48), this);
    this->ExitButton->connect([this]()
        {
            this->getGame()->Exit();
        });

    addObject(this->ExitButton);
    addEventListener(this->ExitButton);
}
PauseState::~PauseState() {
    delete button;
    button = nullptr;
    delete ExitButton;
    ExitButton = nullptr;

}
