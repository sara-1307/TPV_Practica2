#pragma once

#include "MobileObject.h"
class Reward : public MobileObject
{

private:
	int color;
	int FrameAnimation; // El  frame en el que estoy
	float TimeAnimation; // el tiempo de la animacion
	float TimeFrame; // el tiempo del frame

	

public:
	enum class Type
	{
		LEVEL_UP,
		EXTRA_ARROWS
	};

	Reward(Texture* tex, Rectangle rec, PlayState* game, int color, Point2D<> speed);
	void render()  const override;
	bool update(float delta) override;
	void EscribirDatos(std::ostream& archivo) const override;
};


