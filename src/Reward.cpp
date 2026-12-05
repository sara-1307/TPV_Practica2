#include "Reward.h"
#include "game.h"

Reward::Reward(Texture* tex, Rectangle rec, PlayState* game, int color, Point2D<> speed, PowerUp powerup, Type type) : MobileObject(speed,tex,rec,game), FrameAnimation(0), TimeAnimation(0.0f), TimeFrame(10.0f), powerup(powerup),type(type)
{
 
}


void Reward::render()  const
{
	texture->renderFrame(position.to_sdl(), color, FrameAnimation);
}
bool Reward::update(float delta) 
{
	constexpr int LimitTime = 8;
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
		return position.getTopLeftCorner().getY() > Game::WINDOW_HEIGHT - position.getHeight();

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
	
	archivo << estadoATexto(type);
 	MobileObject::EscribirDatos(archivo);

	archivo << " " << color << " " << FrameAnimation << "  "  << "\n";
}
Reward::Reward(PlayState* game, std::istream& archivo, Texture* tex, int linea, PowerUp powerup) : MobileObject(game, archivo, tex, linea)
{
	if (!(archivo >> color >> FrameAnimation) || color < 0 || color > 1 || FrameAnimation < 0 || FrameAnimation > 8)
	{
		throw FileFormatError("saved.txt", linea);
	}
	this->powerup = powerup; 
	TimeAnimation = 0.0f;
	TimeFrame = 10.0f;
}

