#pragma once
#include "GameObject.h"
#include "texture.h"
#include "rectangle.h"
class Label : public  GameObject
{
protected:
	Texture* texture; // textura
	Rectangle position; // posicion y ancho alto
	int Frame1;
	int Frame2;

public: 
	Label(Texture* texture, Rectangle position, GameState* state, int frame1 = 0,int frame2=0);
	void render() const override; 
	bool update(float delta) override;
	void Change(int pos,int pos2);
	
		void EscribirDatos(std::ostream& archivo) const override;
};

