#include "Reward.h"
#include "game.h"
Reward::Reward(Texture* tex, Rectangle rec, PlayState* game, int color, Point2D<> speed) : MobileObject(speed,tex,rec,game), FrameAnimation(0), TimeAnimation(0.0f), TimeFrame(10.0f)
{
 
}


void Reward::render()  const
{
	texture->renderFrame(position.to_sdl(), color, FrameAnimation);
}
bool Reward::update(float delta) 
{
	constexpr int LimitTime = 10;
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
void Reward::EscribirDatos(std::ostream& archivo) const
{

}
