#include "game.h"

#include <string>

#include <SDL3_image/SDL_image.h>

#include "texture.h"
#include <vector>
#include "SDLError.h"
#include "GameError.h"
#include <sstream>
#include "PlayState.h"
#include "MainMenuState.h"





using namespace std;
// uno
// Constantes
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";

constexpr const char* IMAGE_ROOT = "../assets/images/";
constexpr const char* LEVEL_ROOT = "../assets/levels/";

// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec{"bow.png", 1, 2},
	{"arrow.png"},{"balloons.png",7,6},{"Dance.png", 1,6},{"digits.png",1,10},{"butterfly.png", 4,10 },{"volverAlMenu.png"},{"salir.png"},{"nuevaPartida.png"},{ "cargarPartida.png" },{"continuar.png"}, { "guardarPartida.png" },{"menuBackground.png"}, { "rewards.png", 10,8 }
};
void Game::run()
{
	GameState* p = new MainMenuState(this);
	this->pushState(p);
	while (!empty() && !exit)
	{
		float StartTime = SDL_GetTicks();

		this->update(FRAME_PERIOD);
		this->renderGame();
		this->handlethisEvent();


		float FrameTime = SDL_GetTicks() - StartTime;
			if (FrameTime < FRAME_PERIOD)
			{
				SDL_Delay(FRAME_PERIOD - FrameTime);
			}
		
	}
}
Game::Game()	
{
	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw SDLError();

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE,
		WINDOW_WIDTH, WINDOW_HEIGHT,
		0, &window, &renderer))
		throw SDLError();

	// Carga las texturas al inicio
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}
	}
	catch (const GameError& error) {
		std::cout << error.what() << endl;
		for (int i = 0; i < textures.size();i++)
		{
			delete textures[i];

		}
		throw error; // relanza la excepción
	}

	// Configura que se pueden utilizar capas translúcidas
	// SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	exit = false;
}
void Game::borrartextura()
{
	for (int i = 0; i < textures.size(); i++)
	{
		delete textures[i];
		textures[i] = nullptr;
	}
}
Game::~Game()
{
	
	for (int i = 0; i < textures.size();i++)
	{
		delete textures[i];

	}

	
}

void Game::Exit()
{
	this->exit = true;
}
void Game::renderGame() const
{
	SDL_RenderClear(renderer);
	this->render();
	SDL_SetRenderDrawColor(renderer, r, g, b, a);
	SDL_RenderPresent(renderer);
}
void Game::handlethisEvent() {
	//Leemos el evento y si encontramos alguno llamamos la handle events
	SDL_Event event;
	if (SDL_PollEvent(&event))
	{
		if (event.type == SDL_EVENT_QUIT)
		{
			Exit();
		}
		else
		{
			this->handleEvent(event);
		}
		
	}
}
void Game::setBGcolor(float r, float g, float b,float a) 
{
	this->r = r;
	this->g = g;
	this->b = b;
	this->a = a;
}

SDL_Window* Game::getWindow()
	{
	return this->window;
	}

//	FrameTime = SDL_GetTicks() - StartTime;
//	if (FrameTime < FRAME_PERIOD)
//	{
//		SDL_Delay(FRAME_PERIOD - FrameTime);
//	}
//	RevisarMeta();
// 
//	if (NMariposa == 0)
//	{
//		exit = true;
//	}
//}
//

//
//
//void Game::handleEvents()
//{
//	SDL_Event event;
//
//	while (SDL_PollEvent(&event))
//	{
//		if (event.type == SDL_EVENT_QUIT)
//		{
//			exit = true;
//		}
//		else if (event.type == SDL_EVENT_KEY_DOWN)
//		{
//			if (event.key.key == SDLK_S &&
//				(event.key.mod & SDL_KMOD_CTRL))
//			{
//
//				save();
//			}
//			else if (event.key.key == SDLK_O &&
//				(event.key.mod & SDL_KMOD_CTRL))
//			{
//
//				cargar();
//			}
//		}
//
//
//		if (bow->handleEvent(event))
//		{
//			infoBar->updatelife();
//			arrows--;
//		}
//	}
//}

// bool


//int Game::getGoal() const { return goal; }
//int Game::getArrows() const
//{
//	return arrows;
//}
//int Game::getPoint() const
//{
//	return puntuacion;
//}
//int Game::getBallPoint() const
//{
//	return ballpoints;
//}
//int Game::getPoints() const
//{
//	return puntuacion;
//}
 
