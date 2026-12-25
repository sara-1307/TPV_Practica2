#include "MainMenuState.h"

MainMenuState::MainMenuState(Game* game)
    : GameState(game)
{
    this->getGame()->getTexture(this->getGame()->FONDOMENU);
    Button* StartButton = new Button(getGame()->getTexture(Game::NUEVAPARTIDA), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, Game::WINDOW_HEIGHT / 2), 236, 48), this);
    Button* LoadButton = new Button( getGame()->getTexture(Game::CARGARPARTIDA), Rectangle(Point2D<>((Game::WINDOW_WIDTH/2)-100, (Game::WINDOW_HEIGHT / 2) +50), 250, 48), this);
    Button* ExitButton = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2)+150), 73, 48), this);
    //this->LoadButton = new Button(getGame()->getTexture(Game::SALIR), Rectangle(Point2D<>((Game::WINDOW_WIDTH / 2) - 100, (Game::WINDOW_HEIGHT / 2) + 50), 73, 48), this);
    //SOLUCION TEMPORAL HASTA SABER QUE USAR PARA PONER EL FONDO
    Label* BackGround = new Label(getGame()->getTexture(Game::FONDOMENU), Rectangle(Point2D<>(0,0), Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT),this);
    StartButton->connect([this]()
        {
            getGame()->pushState(new PlayState(getGame()));
        });
 
    LoadButton->connect([this]()
        {
            FileDialog* file = new FileDialog(this, "../assets/levels/");
            addObject(file);
            file->openFile([this](std::string ruta)
                {
                    PlayState* game = new PlayState(getGame());
                    getGame()->pushState(game);
                    game->cargar(ruta);
                });
        });
    ExitButton->connect([this]()
        {
            getGame()->Exit();
        });

    addObject(BackGround);
    addObject(StartButton);
    addEventListener(StartButton);
    addObject(ExitButton);
    addEventListener(ExitButton);
    addObject(LoadButton);
    addEventListener(LoadButton);
}
MainMenuState::~MainMenuState() {
}
