#pragma once

#include "rectangle.h"
#include "GameState.h"
#include "SceneObject.h"
#include <array>
#include <istream>
#include <vector>
#include <fstream>
#include <string>
#include "rectangle.h"
#include "Balloon.h"
#include "Arrow.h"

#include <vector>
#include <random>
#include "InfoBar.h"
#include "GameObject.h"
#include "SceneObject.h"
#include <algorithm>
#include <list>
#include "Butterfly.h"
#include "PauseState.h"
#include "FileNotFound.h"

class Bow;
class PlayState;
class PlayState : public GameState
{
protected:

	list <SceneObject*> sceneobject; 

private:

	int totalPoints = 0;
	
	float StartTime = 0;
	float FrameTime = 0;
	bool ganaste = false; // Controla si ganaste o perdiste
	Bow* bow;
	int NMariposa;


	float baldelay;
	int cont;
	int arrows;
	std::mt19937_64 randomGenerator;
	double deltatime;
	int puntuacion;
	int goal;
	int ballpoints;
	InfoBar* infoBar;
	float TimeBalloons;
	int TimeReward;
	int level = 1;
	int Red = 0;
	int Green = 0;
	int Blue = 0;

	bool dialogoabierto;

	void CreateBalloon(); // Crea los globos

public: 
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800; // ancho
	static constexpr int WINDOW_HEIGHT = 600; // altura


	void acabarDialogo();
	PlayState(Game* game);
	~PlayState();
	bool checkCollision(const Rectangle& rect);

	void render() const override;
	//void update();
	bool update(float delta) override; 
	//void handleEvents();
    void handleEvent(const SDL_Event&) override; 
	void addSceneObject(SceneObject* obj);
	void obliterateObject(list<GameObject*>::iterator &i);

	void EscribirDatos(std::ostream& archivo); 
	void Quitarpuntuación(int point);
	void DarPuntuacion(int mul);
	bool loadLevel(string archivo);
	void RevisarMeta();
	void CrearRecompensa(Rectangle position);
	void removeObject(std::list<SceneObject*>::iterator it); 

	void EXTRA_ARROWS();
	void SKIP_LEVEL();
	void QuitarFlechas(); 

	void save(std::string);
	void cargar(std::string);
	void loadFromOutside();
	void saveFromOutside();

	int nuevadir();

	void GenerarMariposas();
	bool QuedanFlechas();
	int getArrows() const;
	int getPuntuacion() const;
};

