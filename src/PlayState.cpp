#include "PlayState.h"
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

PlayState::PlayState()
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
		for (int i = 0; i < textures.size(); i++)
		{
			delete textures[i];
			textures[i] = nullptr;
		}

		throw;
	}



	Rectangle rectArco(Point2D<>(100, 100), 100, 100);
	bow = new Bow(rectArco, getTexture(BOW), Point2D<>(0, 1), arrows, true, Point2D<>(0, 0), this);
	cont = deltatime = puntuacion = TimeBalloons = 0; // Se que deltatime no lo uso es porque quiero preguntarle algo a Rubén y lo dejo para cuando lo pregunte
	infoBar = new InfoBar(getTexture(DIGITS), getTexture(ARROW), getTexture(DANCE), arrows, to_string(goal), this);


	GenerarMariposas();


}
void PlayState::CreateBalloon()
{

	int color = std::uniform_int_distribution<int>(0, 5)(randomGenerator);
	int posx = std::uniform_int_distribution<int>(300, 700)(randomGenerator);
	float velocidad = std::uniform_real_distribution<float>(0.1f, 0.3f)(randomGenerator);
	Rectangle rectball(Point2D<>(posx, WINDOW_HEIGHT + 90), 90, 90);
	Balloon* bal = new Balloon(rectball, color, Point2D<>(0, -velocidad), getTexture(BALLOON), this);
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
