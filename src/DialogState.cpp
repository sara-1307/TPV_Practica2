#include "DialogState.h"
#include "game.h"
DialogState::DialogState(Game* game, GameState* below, Mode mode, FileDialog::Callback cb) : GameState(game), below(below)
{
    FileDialog* file = new FileDialog(this, "../assets/levels/");
    file->setOnClose([this]() { getGame()->popState(); });   
    addObject(file);  

    if (mode == Mode::Open)
    {
        file->openFile(cb);
    }
    else
    {
        file->saveFile(cb);
    }
   
}
void DialogState::render() const
{
    below->render();   //Vemos el jeugo conjelado 
}
