#include "PauseState.h"
#include "game.h"

PauseState::PauseState(Game* game,PlayState* thisGame) : GameState(game)
{
    Game* aux = game;
    this->thisGame = thisGame;
    this->button = new Button(aux->getTexture(Game::CONTINUAR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2)-100, (Game::WINDOW_HEIGHT / 2) - 50), 166, 48), this);

    this->button->connect([this]()
        {
            this->getGame()->popState();
        });

    addObject(this->button);
    addEventListener(this->button);
    //LoadButton
    this->Load = new Button(getGame()->getTexture(Game::CARGARPARTIDA), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 50), 250, 48), this);
    this->Load->connect([this]()
        {
            this->thisGame->loadFromOutside();
            this->getGame()->popState();
        });

    addObject(this->Load);
    addEventListener(this->Load);
    //SaveButton
    this->Save = new Button(getGame()->getTexture(Game::GUARDARPARTIDA), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 150), 250, 48), this);
    this->Save->connect([this]()
        {
            this->thisGame->saveFromOutside();
            this->getGame()->popState();
        });

    addObject(this->Save);
    addEventListener(this->Save);

    //Exit button
    this->ExitButton = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 250), 73, 48), this);
    this->ExitButton->connect([this]()
        {
            this->getGame()->Exit();
        });

    addObject(this->ExitButton);
    addEventListener(this->ExitButton);
}
void PauseState::render() const {
    this->thisGame->render();
    GameState::render();
    
}
PauseState::~PauseState() {
    delete Save;
    delete Load;
    delete button;
    button = nullptr;
    delete ExitButton;
    ExitButton = nullptr;

}
