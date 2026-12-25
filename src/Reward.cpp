#include "Reward.h"
#include "game.h"

Reward::Reward(Texture* tex, Rectangle rec, PlayState* game, int color, Point2D<> speed, PowerUp powerup, Type type)
	: MobileObject(speed, tex, rec, game),   //Me parece ilegal que me haya llorado por esto
	color(color),
	FrameAnimation(0),
	TimeAnimation(0.0f),
	TimeFrame(10.0f),
	type(type),
	powerup(powerup)
{
}

bool Reward::hit(const Rectangle& obj)  
{
	if (SceneObject::hit(obj) && !death) // Si me han dado y es la primera vez que me dan
	{

		powerup(); 

		death = true;
		return true;
	}

	return false;
}

void Reward::render()  const
{
	texture->renderFrame(position.to_sdl(), color, FrameAnimation);
}
bool Reward::update(float delta) 
{
	if (death)
	{
		std::cout << "ADIOS REWARD WASFASFA";
		this->removeFromScene();
		return false; 
	}
	constexpr int LimitTime = 6;
		if (TimeAnimation >= TimeFrame)
		{
			TimeAnimation = 0;
			if (FrameAnimation <= LimitTime)
			{
				FrameAnimation++;

			}
			else
			{
				FrameAnimation = 0;
			}
		}
		else
		{
			TimeAnimation += delta;
		}

		position.move(Speed * delta); 
		/*if (!position.getTopLeftCorner().getY() < Game::WINDOW_HEIGHT) {
			position.getTopLeftCorner().getY() > -position.getHeight();
		}
		return position.getTopLeftCorner().getY() < Game::WINDOW_HEIGHT;*/

}
std::string Reward::estadoATexto(Type e) const
{
	switch (e) {
	case Type::LEVEL_UP:  return "LEVEL_UP";
	case Type::EXTRA_ARROWS:  return "EXTRA_ARROWS";
	default:                 return "Desconocido";
	}
}
void Reward::EscribirDatos(std::ostream& archivo) const
{ 
	
	archivo << estadoATexto(type)<<" ";
 	MobileObject::EscribirDatos(archivo);

	archivo << " " << color << " " << FrameAnimation << "  "  << "\n";
}
Reward::Reward(PlayState* game, std::istream& archivo, Texture* tex, int linea, PowerUp powerup, Type type) : MobileObject(game, archivo, tex, linea)
{
	if (!(archivo >> color >> FrameAnimation) || color < 0 || color > 1 || FrameAnimation < 0 || FrameAnimation > 9)
	{
		throw FileFormatError("saved.txt", linea);
	}
	this->powerup = powerup; 
	TimeAnimation = 0.0f;
	TimeFrame = 10.0f;
}

