#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <array>
#include <istream>
#include <vector>

#include <string>
#include "rectangle.h"


#include <vector>
#include <random>
#include "gameStateMachine.h"




#include <list>

#include "FileNotFound.h"

using namespace std;

// Declaraciones anticipadas
class Texture;
// uno
/**
 * Clase principal del juego.
 */
class Bow;
class PlayState;
class Game: private GameStateMachine
{
public:
	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800; // ancho
	static constexpr int WINDOW_HEIGHT = 600; // altura
	//Es crimen de guerra o no?

	enum TextureName
	{
		BOW = 0,
		ARROW,
		BALLOON,
		DANCE,
		DIGITS,
		BUTTERFLY,
		VOLVERALMENU,
		SALIR,
		NUEVAPARTIDA,
		CARGARPARTIDA,
		CONTINUAR,
		GUARDARPARTIDA,
		FONDOMENU,
		REWARDS,
		NUM_TEXTURES
	};

private:
	SDL_Window* window;
	SDL_Renderer* renderer;
	std::array<Texture*, NUM_TEXTURES> textures;
	bool exit;

	float r, g, b, a;

	

	

public:
	using GameStateMachine::pushState;
	using GameStateMachine::replaceState;
	using GameStateMachine::popState;

	Game();
	~Game();
	void  run();
	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;
	void borrartextura();
	void setBGcolor(float r,float g,float b,float a);

	void renderGame() const;
	void handlethisEvent();
	void Exit();
	SDL_Window* getWindow();

};

inline Texture*
Game::getTexture(TextureName name) const
{
	return textures[name];
}


#endif // GAME_H
