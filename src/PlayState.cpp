#include "PlayState.h"
#include "PauseState.h"
#include "EndState.h"
#include"fileDialog.h"
#include "Bow.h"
#include "DialogState.h"
constexpr const char* const WINDOW_TITLE = "Bow & Arrow 1.0";

constexpr const char* IMAGE_ROOT = "../assets/images/";
constexpr const char* LEVEL_ROOT = "../assets/levels/";

using PowerUp = std::function<void()>;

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
	TimeReward = 5; 


	Rectangle rectArco(Point2D<>(100, 100), 100, 100);
	 
	bow = new Bow(rectArco, game->getTexture(Game::BOW), Point2D<>(0, 1), arrows, true, Point2D<>(0, 0), this);
	cont = deltatime = puntuacion = TimeBalloons = 0; // Se que deltatime no lo uso es porque quiero preguntarle algo a Rubén y lo dejo para cuando lo pregunte
	infoBar = new InfoBar(game->getTexture(Game::DIGITS), game->getTexture(Game::ARROW), game->getTexture(Game::DANCE), arrows, to_string(goal), this);
	this->gameObjectList.push_back(bow);
	this->gameObjectList.push_back(infoBar);
	dialogoabierto = false; 

	GenerarMariposas();


}
void PlayState::CreateBalloon()
{
	
	int color = std::uniform_int_distribution<int>(0, 5)(randomGenerator);
	int posx = std::uniform_int_distribution<int>(300, 700)(randomGenerator);
	float velocidad = std::uniform_real_distribution<float>(0.1f, 0.3f)(randomGenerator);
	Rectangle rectball(Point2D<>(posx, WINDOW_HEIGHT + 90), 90, 90);
	Balloon* bal = new Balloon(rectball, color, Point2D<>(0, -velocidad), tex->getTexture(Game::BALLOON), this);
	addSceneObject(bal);
}


PlayState::~PlayState()
{
	//NO LLAMAR DE NUEVO AL DESTRUCOR DE GAMESTATE, YA LO HACE SOLITO
}
void PlayState::render() const
{
	GameState::render();
}

void PlayState::QuitarFlechas()
{
	arrows--; 
}

void PlayState::CrearRecompensa(Rectangle position)
{
	
	float probabilidad = std::uniform_real_distribution<float>(0.0f, 1.0f)(randomGenerator);
	if (probabilidad > 0.3f) //Si no toca no toca
	{
		return; 
	}
	int color = std::uniform_int_distribution<int>(0, 1)(randomGenerator); 
	
	Rectangle rec(Point2D<>(position.getTopLeftCorner().getX(), position.getTopLeftCorner().getY()), 50, 30);
	Texture* rewardTexture = tex->getTexture(Game::REWARDS); /// Un puntero que pide otro puntero apra un metodo parece un chiste malo
	
	switch(color){ // Ruben al fin estamos usando los swutch es un mialoro
	
	case 1:
	{
		Reward* reward = new Reward(rewardTexture, rec, this, color, Point2D<>(0, 0.01f), [this]() { EXTRA_ARROWS(); }, Reward::Type::EXTRA_ARROWS);
		addSceneObject(reward);
		break;
	}
	case 0:
	{
		Reward* reward = new Reward(rewardTexture, rec, this, color, Point2D<>(0, 0.01f), [this]() { SKIP_LEVEL(); }, Reward::Type::LEVEL_UP);
		addSceneObject(reward);
		break;
	}
	default:break;
	}
		
	
}
void PlayState::acabarDialogo()
{
	dialogoabierto = false; 
}
void PlayState::SKIP_LEVEL()
{
	puntuacion = goal;
}
bool PlayState::update(float delta)
{
	//Preguntar como seguir heredando el gamestate
     //GameState::update(delta); 
	FrameTime = SDL_GetTicks() - StartTime;
	if (FrameTime < FRAME_PERIOD)
	{
		SDL_Delay(FRAME_PERIOD - FrameTime);
	}
	
	 
		auto it = gameObjectList.begin(); 
		while (it != gameObjectList.end())
		{
			
			if (!(*it)->update(FRAME_PERIOD))
			{
				if (*it == bow)
				{
					getGame()->Exit();
					return false;
				}
				else
				{
					obliterateObject(it);
				}
			}
			else
			{
				it++;
			}
		}
	 	
	 	TimeBalloons += FRAME_PERIOD;
	 	if (TimeBalloons >= baldelay)
	 	{
	 		CreateBalloon();
	 		TimeBalloons = 0;
	 	}
	 
	 	
	 
	 	
	 	RevisarMeta();
	 	if (NMariposa == 0)
	 	{
			this->getGame()->Exit();
	 	}

	 return true; 
}
void PlayState::handleEvent(const SDL_Event& event)
{
	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
	{
		getGame()->pushState(new PauseState(this->getGame(),this)); //NO puedo mas
		return;
	}
			else if (event.type == SDL_EVENT_KEY_DOWN)
			{
				if (event.key.key == SDLK_S &&
					(event.key.mod & SDL_KMOD_CTRL))
				{
					dialogoabierto = true; 
				

					FileDialog* file = new FileDialog(this, "../assets/levels/");
					file->setOnClose([this](){acabarDialogo();}); // Esto me recuerda a pbli
					gameObjectList.push_back(file);
					file->saveFile([this](std::string archivo) {save(archivo); });
					std::cout << file;
					//delete f;
				}
				else if (event.key.key == SDLK_O &&
					(event.key.mod & SDL_KMOD_CTRL))
				{
					FileDialog* file = new FileDialog(this, "../assets/levels/");
					gameObjectList.push_back(file);
					file->openFile([this](std::string archivo) {cargar(archivo); });
					//delete f;
					
				}
			}
	
	
			if (bow->handleEvent(event))
			{
				arrows--;
			}
		//}
}
void PlayState::loadFromOutside()
{
	/*FileDialog* f = new FileDialog(this, "../assets/levels/");
	gameObjectList.push_back(f);
	f->openFile([this](std::string archivo) {cargar(archivo); });*/
	getGame()->pushState(new DialogState(getGame(), this, DialogState::Mode::Open, // He creado un estado que es el de abrir la ventanita aunque podria heredar el pausestate  y simplemente	qe gestionas la ventana pero ya no puedo maaaasssss
     [this](std::string a) { cargar(a); }));
}
void PlayState::saveFromOutside() {
	getGame()->pushState(new DialogState(getGame(), this, DialogState::Mode::Save,
		[this](std::string a) { save(a); }));
	/*FileDialog* f = new FileDialog(this, "../assets/levels/");
	gameObjectList.push_back(f);
	f->saveFile([this](std::string archivo) {save(archivo); });*/
}
void PlayState::EscribirDatos(std::ostream& archivo)
{
	archivo << "Game " << level << " " << puntuacion << " " << arrows << " " << ganaste <<" "<< totalPoints << "\n";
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
	this->totalPoints += ballpoints * mul + extra;
	std::cout << puntuacion; 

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
			this->getGame()->setBGcolor(Red, Green, Blue, 1);
		}
		else
		{
			archi.close();
			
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

bool PlayState::QuedanFlechas()
{
	return arrows != 0; 
}
void PlayState::save(std::string archiv)
{
	ofstream out(archiv);
	EscribirDatos(out);
	bow->EscribirDatos(out);
	for (list<SceneObject*>::iterator it = sceneobject.begin(); it != sceneobject.end(); ++it)
	{
		(*it)->EscribirDatos(out);
	}

}
void PlayState::cargar(std::string archiv) // Nota para mi Importante como esto son constructoras lo que estoy usando se llama primero al del padre y leugo al hijo, esto hace que cuando se lea el archivo el padre sea el primero en leer por lo que los atributos se tienen que guardar en el mismo orden de lectura es decir atributos del padre y leugo del hijo, lo pongo porque me implosiono en proyecto 100000 veces por esto y es bueno tenerlo en cosideración en futuro 
{
	ifstream archivo(archiv);
	if (!archivo.is_open())
	{
		throw FileNotFound(archiv);
	}
	string tipo;
	int nivelGuardado;
	int puntuacionGuardada;
	int puntuacionTotalGuardada;
	int flechasGuardadas;
	bool victoriaGuardada;
	archivo >> tipo >> nivelGuardado >> puntuacionGuardada >> flechasGuardadas >> victoriaGuardada >> puntuacionTotalGuardada;
	if (!archivo || tipo != "Game")
	{
		throw FileFormatError(archiv, 1);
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
	for (SceneObject* s : sceneobject)
	{
		gameObjectList.remove(s);   
		delete s;                 
	}

	sceneobject.clear();         
	level = nivelGuardado;
	puntuacion = puntuacionGuardada;
	totalPoints = puntuacionTotalGuardada;
	arrows = flechasGuardadas;
	ganaste = victoriaGuardada;

	int linea = 1;
	string contenido;
	try
	{
		while (getline(archivo, contenido)) // Super util te consigue tal cual la linea 
		{
			linea++;
			istringstream datos(contenido);

			string tipo;
			datos >> tipo;
			if (tipo == "Butterfly")
			{
				Butterfly* but = new Butterfly(this, datos, tex->getTexture(Game::BUTTERFLY), linea);
				addSceneObject(but);
			}
			else if (tipo == "Balloon")
			{
				Balloon* bal = new Balloon(this, datos, tex->getTexture(Game::BALLOON), linea);
				addSceneObject(bal);
			}
			else if (tipo == "Arrow")
			{
				Arrow* arrow = new Arrow(this, datos, tex->getTexture(Game::ARROW), linea);
				addSceneObject(arrow);
			}
			else if (tipo == "Bow")
			{
				gameObjectList.remove(bow);
				delete bow;
				bow = new Bow(this, datos, tex->getTexture(Game::BOW), linea);
				gameObjectList.push_back(bow);
			}
			else if (tipo == "EXTRA_ARROWS")
			{

				Texture* rewardTexture = tex->getTexture(Game::REWARDS); /// Un puntero que pide otro puntero apra un metodo parece un chiste malo
				Reward* reward = new Reward(this, datos, rewardTexture, linea, [this]() { EXTRA_ARROWS(); }, Reward::Type::EXTRA_ARROWS);
				addSceneObject(reward);
			}
			else if (tipo == "LEVEL_UP")
			{

				Texture* rewardTexture = tex->getTexture(Game::REWARDS); /// Un puntero que pide otro puntero apra un metodo parece un chiste malo
				Reward* reward = new Reward(this, datos, rewardTexture, linea, [this]() { SKIP_LEVEL(); }, Reward::Type::LEVEL_UP);
				addSceneObject(reward);
			}
			else
			{
				
				
				throw FileFormatError(archiv, linea);
			}
		}
	}
	
	catch(const FileFormatError&)
	{
		throw FileFormatError(archiv, linea);
	}
}

int PlayState::getArrows() const
{ 
	return arrows;
}
int PlayState::getPuntuacion() const 
{ 
	return puntuacion;
}
void PlayState::EXTRA_ARROWS()
{ 
	arrows += 1;
	
}
int PlayState::nuevadir()
{
	return std::uniform_int_distribution<int>(-1, 1)(randomGenerator);

}
void PlayState::addSceneObject(SceneObject* obj)
{
	GameState::addObject(obj);
	sceneobject.push_back(obj);
	obj->setListIterator(std::prev(sceneobject.end()));   //El ultimo siempre va a ser el que acabo de meter
}

void PlayState::removeObject(std::list<SceneObject*>::iterator it)
{
	sceneobject.erase(it);
}

void PlayState::obliterateObject(list<GameObject*>::iterator& i)
{
	GameObject* obj = *i;
	i = gameObjectList.erase(i);
	obj->removeFromScene();   // lo saca de sceneobject sin recorrer la lista
	delete obj;               // siempre después de quitarlo
}
//void PlayState::addSceneObject(SceneObject* obj) { version antigua
//	GameState::addObject(obj);
//	sceneobject.push_back(obj);
//}
void PlayState::GenerarMariposas()
{
	
	for (int i = 0; i < NMariposa; i++)
	{
		int posx = std::uniform_int_distribution<int>(100, 500)(randomGenerator);
		int posy = std::uniform_int_distribution<int>(100, 500)(randomGenerator);
		float cambiotiempo = std::uniform_int_distribution<int>(3000, 10000)(randomGenerator);
		float velocidad = std::uniform_real_distribution<float>(0.01f, 0.2f)(randomGenerator);
		Rectangle rectball(Point2D<>(posx, posy), 50, 50);
		Butterfly* but = new Butterfly(Point2D<>(0, 0), rectball, Point2D<>(velocidad, velocidad), tex->getTexture(Game::BUTTERFLY), cambiotiempo, this);
		this->addSceneObject(but);

	}
}
//void PlayState::obliterateObject(list<GameObject*>::iterator &i) // No em mates alez version lineal
//{
//
//	GameObject* obj = *i;
//
//	
//	i = gameObjectList.erase(i);
//
//	
//	auto it = sceneobject.begin();
//
//	while (it != sceneobject.end())
//	{
//		if (*it == obj)
//		{
//			it = sceneobject.erase(it);
//		}
//		else
//		{
//			it++;
//		}
//	}
//
//	
//	delete obj;
//}

void PlayState::RevisarMeta()
{
	if (puntuacion >= goal)
	{
		level++;
		if (!(loadLevel((to_string(level) + ".txt"))))
		{
			this->getGame()->popState();
			this->getGame()->pushState(new EndState(this->getGame(),this->totalPoints,this->level));
			
		}
		else
		{
			
			for (auto it = gameObjectList.begin(); it != gameObjectList.end(); ++it)
			{
				delete* it;          
			}
			gameObjectList.clear();  
			sceneobject.clear();     

			puntuacion = 0;
			TimeBalloons = 0;
			Rectangle rectArco(Point2D<>(100, 100), 100, 100);
			bow = new Bow(rectArco, this->getGame()->getTexture(Game::BOW), Point2D<>(0, 1), arrows, true, Point2D<>(0, 0), this);
			infoBar = new InfoBar(this->getGame()->getTexture(Game::DIGITS), this->getGame()->getTexture(Game::ARROW), this->getGame()->getTexture(Game::DANCE), arrows, to_string(goal), this);
			this->gameObjectList.push_back(bow);
			this->gameObjectList.push_back(infoBar);
			infoBar->PuntosProsimoNivel(to_string(goal), this->getGame()->getTexture(Game::DIGITS));
			
			
				

			GenerarMariposas();


		}
	}
}
