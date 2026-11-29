#pragma once

#include "texture.h"
#include "rectangle.h"
#include "GameObject.h"
#include "FileFormatError.h"
#include <fstream>
class PlayState;
class SceneObject : public GameObject
{
protected:
	Texture* texture; // textura
	Rectangle position; // posicion y ancho alto
	bool death;
	PlayState* getState() const;

public:
	virtual bool hit(const Rectangle& obj);
	void explotados();
	SceneObject(Texture* tex, Rectangle rec, PlayState* game);
	void EscribirDatos(std::ostream& archivo) const override;
	SceneObject(PlayState* game, std::istream& archivo, Texture* tex, int linea);
	
};



