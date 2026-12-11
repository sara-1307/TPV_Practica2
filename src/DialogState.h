#pragma once
#include "GameState.h"
#include "fileDialog.h"
class DialogState : public GameState // Clase para parara el jeugo meintras se habre la ventana de dialgoo
{
private:
	GameState* below;
public:
	enum class Mode { Open, Save };
	DialogState(Game* game, GameState* below, Mode mode, FileDialog::Callback cb);
	void render() const override;
};

