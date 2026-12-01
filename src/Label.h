#pragma once
#include "GameObject.h"
#include "texture.h"
#include "rectangle.h"
class Label : public  GameObject
{
protected:
	Texture* texture; // textura
	Rectangle position; // posicion y ancho alto

public: 
	Label(Texture* texture, Rectangle position, GameState* state);
	void render() const override; 
	bool update(float delta) override;
		void EscribirDatos(std::ostream& archivo) const override;
};

