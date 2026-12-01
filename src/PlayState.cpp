#include "PlayState.h"
#include "Bow.h"
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";

constexpr const char* IMAGE_ROOT = "../assets/images/";
constexpr const char* LEVEL_ROOT = "../assets/levels/";



PlayState::PlayState(Game* game) : GameState(game)
{
	try
	{
		if (!loadLevel(to_string(level) + ".txt"))
		{
			throw FileNotFound(to_string(level) + ".txt");
		}
	}
	catch (const GameError&)
	{
		game->borrartextura();

		throw;
	}



	Rectangle rectArco(Point2D<>(100, 100), 100, 100);
	bow = new Bow(rectArco, game->getTexture(Game::BOW), Point2D<>(0, 1), arrows, true, Point2D<>(0, 0), this);
	cont = deltatime = puntuacion = TimeBalloons = 0; // Se que deltatime no lo uso es porque quiero preguntarle algo a Rubén y lo dejo para cuando lo pregunte
	infoBar = new InfoBar(game->getTexture(Game::DIGITS), game->getTexture(Game::ARROW), game->getTexture(Game::DANCE), arrows, to_string(goal), this);
	this->gameObjectList.push_back(bow);
	this->gameObjectList.push_back(infoBar);


	GenerarMariposas();


}
void PlayState::CreateBalloon()
{

	int color = std::uniform_int_distribution<int>(0, 5)(randomGenerator);
	int posx = std::uniform_int_distribution<int>(300, 700)(randomGenerator);
	float velocidad = std::uniform_real_distribution<float>(0.1f, 0.3f)(randomGenerator);
	Rectangle rectball(Point2D<>(posx, WINDOW_HEIGHT + 90), 90, 90);
	Balloon* bal = new Balloon(rectball, color, Point2D<>(0, -velocidad), tex->getTexture(Game::BALLOON), this);
	addObject(bal);


}
PlayState::~PlayState()
{
	list<SceneObject*>::iterator it = sceneobject.begin();
	while (it != sceneobject.end())
	{
		delete* it;
		it = sceneobject.erase(it);
	}

	

	delete bow;
	delete infoBar;
}
void PlayState::render() const
{

	GameState::render();
}
bool PlayState::update(float delta)
{
     GameState::update(delta); 
	 	//infoBar->update(arrows, getTexture(ARROW), FRAME_PERIOD, puntuacion);
	 	for (auto it =gameObjectList.begin(); it != gameObjectList.end(); it++)
	 	{
	 		(*it)->update(FRAME_PERIOD);
	 	}
	 	TimeBalloons += FRAME_PERIOD;
	 	if (TimeBalloons >= baldelay)
	 	{
	 		CreateBalloon();
	 		TimeBalloons = 0;
	 	}
	 	// globos
	 
	 	auto it = sceneobject.begin();
	 	while (it != sceneobject.end())
	 	{
	 		if (!(*it)->update(FRAME_PERIOD))
	 		{
	 			delete* it;
	 			it = sceneobject.erase(it);
	 		}
	 		else
	 		{
	 			it++;
	 		}
	 	}
	 
	 	//arco
	 	if (!bow->update(FRAME_PERIOD)) exit = true;
	 
	 	FrameTime = SDL_GetTicks() - StartTime;
	 	if (FrameTime < FRAME_PERIOD)
	 	{
	 		SDL_Delay(FRAME_PERIOD - FrameTime);
	 	}
	 	//RevisarMeta();
	 	if (NMariposa == 0)
	 	{
	 		exit = true;
	 	}

	 return true; 
}
void PlayState::handleEvent(const SDL_Event& event)
{
	
		//while (event)
		// 
		//{

	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
	{
		getGame()->pushState(new PauseState(this)); //NO puedo mas
		return;
	}

			if (event.type == SDL_EVENT_QUIT)
			{
				exit = true;
			}
			else if (event.type == SDL_EVENT_KEY_DOWN)
			{
				if (event.key.key == SDLK_S &&
					(event.key.mod & SDL_KMOD_CTRL))
				{
	
					save();
				}
				else if (event.key.key == SDLK_O &&
					(event.key.mod & SDL_KMOD_CTRL))
				{
	
					cargar();
				}
			}
	
	
			if (bow->handleEvent(event))
			{
				infoBar->updatelife();
				arrows--;
			}
		//}
}

void PlayState::EscribirDatos(std::ostream& archivo)
{
	archivo << "Game " << level << " " << puntuacion << " " << arrows << " " << ganaste << "\n";
}
void PlayState::Quitarpuntuación(int point)
{
	if (puntuacion != 0)
	{
		puntuacion -= point;
	}
	NMariposa--;

}
void PlayState::DarPuntuacion(int mul)
{
	int extra = 0;
	if (mul > 1)
	{
		extra = 1 * mul; // Te sumo la cantidad de globos extras que has destruido con la misma flecha 
	}
	puntuacion += ballpoints * mul + extra;

}
bool PlayState::loadLevel(string archivo)
{
	int line = 0;
	ifstream archi(string(LEVEL_ROOT) + archivo);
	if (!archi)
	{
		return false;
	}
	string palabras;
	while (archi >> palabras)
	{
		line++;
		if (palabras[0] == '#') archi.ignore(1000, '\n');
		else if (palabras == "arrows")
		{
			archi >> arrows;

		}
		else if (palabras == "baldelay")
		{
			archi >> baldelay;

		}
		else if (palabras == "butterfly")
		{
			archi >> NMariposa;
		}
		else if (palabras == "goal")
		{
			archi >> goal;

		}
		else if (palabras == "balpoints")
		{
			archi >> ballpoints;

		}
		else if (palabras == "bgcolor")
		{
			archi >> Red >> Green >> Blue;

		}
		else
		{
			archi.close();
			throw FileFormatError(archivo, line);
		}
		if (archi.fail())
		{
			archi.close();
			throw FileFormatError(archivo, line);
		}
	}
	archi.close();
	return true;

}
bool PlayState::checkCollision(const Rectangle& rect)
{


	auto it = sceneobject.begin();

	while (it != sceneobject.end() && !((*it)->hit(rect))) //Recorro hasta encontrar un globo con el que choque 
	{

		it++;
	}
	if (it != sceneobject.end())
	{

		return true;
	}
	return false;
}
void PlayState::save()
{
	ofstream out("saved.txt");
	EscribirDatos(out);
	bow->EscribirDatos(out);
	for (list<SceneObject*>::iterator it = sceneobject.begin(); it != sceneobject.end(); ++it)
	{
		(*it)->EscribirDatos(out);
	}

}
void PlayState::cargar() // Nota para mi Importante como esto son constructoras lo que estoy usando se llama primero al del padre y leugo al hijo, esto hace que cuando se lea el archivo el padre sea el primero en leer por lo que los atributos se tienen que guardar en el mismo orden de lectura es decir atributos del padre y leugo del hijo, lo pongo porque me implosiono en proyecto 100000 veces por esto y es bueno tenerlo en cosideración en futuro 
{
	ifstream archivo("saved.txt");

	if (!archivo.is_open())
	{
		throw FileNotFound("saved.txt");
	}
	string tipo;
	int nivelGuardado;
	int puntuacionGuardada;
	int flechasGuardadas;
	bool victoriaGuardada;
	archivo >> tipo >> nivelGuardado >> puntuacionGuardada >> flechasGuardadas >> victoriaGuardada;
	if (!archivo || tipo != "Game")
	{
		throw FileFormatError("saved.txt", 1);
	}
	try
	{
		if (!loadLevel(to_string(level) + ".txt"))
		{
			throw FileNotFound(to_string(level) + ".txt");
		}
	}
	catch (const GameError&)
	{
		tex->borrartextura();

		throw;
	}
	archivo.ignore(numeric_limits<streamsize>::max(), '\n'); // Por los saltos de lineas que se quedaba sin saltar y me estaba dando demasiados problemas 
	level = nivelGuardado;
	puntuacion = puntuacionGuardada;
	arrows = flechasGuardadas;
	ganaste = victoriaGuardada;
	auto it = sceneobject.begin();
	int linea = 1;
	while (it != sceneobject.end())
	{
		delete* it;
		it = sceneobject.erase(it);
	}
	string contenido;
	while (getline(archivo, contenido)) // Super util te consigue tal cual la linea 
	{
		linea++;
		istringstream datos(contenido);

		string tipo;
		datos >> tipo;
		if (tipo == "Butterfly")
		{
			Butterfly* but = new Butterfly(this, datos, tex->getTexture(Game::BUTTERFLY), linea);
			addObject(but);
		}
		else if (tipo == "Balloon")
		{
			Balloon* bal = new Balloon(this, datos, tex->getTexture(Game::BALLOON), linea);
			addObject(bal);
		}
		else if (tipo == "Arrow")
		{
			Arrow* arrow = new Arrow(this, datos, tex->getTexture(Game::ARROW), linea);
			addObject(arrow);
		}
		else if (tipo == "Bow")
		{
			delete bow;
			bow = new Bow(this, datos, tex->getTexture(Game::BOW), linea);


		}
		else
		{
			for (auto it = sceneobject.begin(); it != sceneobject.end(); it++)
			{
				delete* it;
				it = sceneobject.erase(it);
			}
			if (bow != nullptr)
			{
				delete bow;
			}
			throw FileFormatError("saved.txt", linea);
		}
	}
}

int PlayState::nuevadir()
{
	return std::uniform_int_distribution<int>(-1, 1)(randomGenerator);

}
void PlayState::GenerarMariposas()
{
	;
	for (int i = 0; i < NMariposa; i++)
	{
		int posx = std::uniform_int_distribution<int>(100, 500)(randomGenerator);
		int posy = std::uniform_int_distribution<int>(100, 500)(randomGenerator);
		float cambiotiempo = std::uniform_int_distribution<int>(3000, 10000)(randomGenerator);
		float velocidad = std::uniform_real_distribution<float>(0.01f, 0.2f)(randomGenerator);
		Rectangle rectball(Point2D<>(posx, posy), 50, 50);
		Butterfly* but = new Butterfly(Point2D<>(0, 0), rectball, Point2D<>(velocidad, velocidad), tex->getTexture(Game::BUTTERFLY), cambiotiempo, this);
		sceneobject.push_back(but);

	}
}

