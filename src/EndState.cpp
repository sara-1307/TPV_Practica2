#include "EndState.h"
EndState::EndState( Game* state,int puntos,int nivel)
    : GameState(state)
{   
   
    int aux = puntos;
    int value = 0;
    int i = 1;
    while(aux != 0){
        
        value = aux % 10;
        aux = aux / 10;

        Label* point = new Label(getGame()->getTexture(Game::DIGITS), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - (100 * i), Game::WINDOW_HEIGHT / 2), 80, 80), this,0,value);
        addObject(point);
        i++;
    }

    Label* lvl = new Label(getGame()->getTexture(Game::BUTTERFLY), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2)-300, Game::WINDOW_HEIGHT / 3), 80, 80), this, 0, value);
    addObject(lvl);
    aux = nivel-1;
    value = 0;
    i = 1;
    while (aux != 0) {

        value = aux % 10;
        aux = aux / 10;

        Label* point = new Label(getGame()->getTexture(Game::DIGITS), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - (100 * i), Game::WINDOW_HEIGHT / 3), 80, 80), this, 0, value);
        addObject(point);
        i++;
    }
    

    
   Button* backtomenu = new Button(getGame()->getTexture(Game::VOLVERALMENU), Rectangle(Point2D<>(400, 400), 273, 48), this);

    backtomenu->connect([this]()
        {
            getGame()->popState();
        });

    Button* exitGame = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>(400, 250), 73, 48), this);

    exitGame->connect([this]() {
        getGame()->Exit();
        });
    addObject(exitGame);
    addEventListener(exitGame);
    addObject(backtomenu);
    addEventListener(backtomenu);
}
EndState::~EndState() {
    

}
