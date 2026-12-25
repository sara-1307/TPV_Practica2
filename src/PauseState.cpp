#include "PauseState.h"
#include "Button.h"
#include "game.h"

PauseState::PauseState(Game* game,PlayState* thisGame) : GameState(game)
{
    Game* aux = game;
    this->thisGame = thisGame;
    Button* button = new Button(aux->getTexture(Game::CONTINUAR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2)-100, (Game::WINDOW_HEIGHT / 2) - 200), 166, 48), this);

    button->connect([this]()
        {
            this->getGame()->popState();
        });

    addObject(button);
    addEventListener(button);
    //LoadButton
    Button* Load = new Button(getGame()->getTexture(Game::CARGARPARTIDA), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) -100), 250, 48), this);
    Load->connect([this]()
        {
            PlayState* p = this->thisGame;       // copia local antes de que el estado se destruya
            this->getGame()->popState();   // quita la pausa
            p->loadFromOutside();          // apila el diálogo
        });

    addObject(Load);
    addEventListener(Load);
    //SaveButton
    Button* Save = new Button(getGame()->getTexture(Game::GUARDARPARTIDA), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 0), 250, 48), this);
    Save->connect([this]()
        {
            PlayState* p = this->thisGame;
            this->getGame()->popState();
            p->saveFromOutside();
        });

    addObject(Save);
    addEventListener(Save);

    //Exit button
    Button* ExitButton = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 100), 73, 48), this);
    ExitButton->connect([this]()
        {
            this->getGame()->Exit();
        });

    addObject(ExitButton);
    addEventListener(ExitButton);

    Button* backtomenu = new Button(getGame()->getTexture(Game::VOLVERALMENU), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 200), 250, 48), this);

    backtomenu->connect([this]()
        {
              
            this->getGame()->popState();         // tengo que hacerlo dos veces 
            this->getGame()->popState();
        });


    addObject(backtomenu);
    addEventListener(backtomenu);
}
void PauseState::render() const {
    this->thisGame->render();
    GameState::render();
    
}
PauseState::~PauseState() {
   

}

