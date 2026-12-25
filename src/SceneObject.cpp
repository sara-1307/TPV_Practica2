#include "SceneObject.h"
#include "PlayState.h"
bool SceneObject::hit(const Rectangle& obj)
{
	if (position.hasIntersection(obj))
	{
		return true;
	}
	return false;
}
void SceneObject::EscribirDatos(std::ostream& archivo) const
{
	archivo << position.getTopLeftCorner().getX() << " " << position.getTopLeftCorner().getY() << " " << position.getWidth() << " "
		<< position.getHeight() << " " << death << " ";
}

void SceneObject::setListIterator(std::list<SceneObject*>::iterator it)
{
	listIt = it;
	enLista = true;
}

void SceneObject::removeFromScene()
{
	if (enLista)
	{
		std::cout << "adios";
		getState()->removeObject(listIt);
		enLista = false;
	}
}

PlayState* SceneObject::getState() const 
{
	return static_cast<PlayState*>(state);
}
SceneObject::SceneObject(PlayState* game, std::istream& archivo,
	Texture* texture, int linea)
	: GameObject(game), texture(texture)
{
	float x, y, w, h;

	if (!(archivo >> x >> y >> w >> h >> death) || w < 0 || h < 0)
	{
		throw FileFormatError("saved.txt", linea);
	}

	position = Rectangle({ x, y }, w, h);
}
SceneObject::SceneObject(Texture* tex, Rectangle rec, PlayState* game)
	: GameObject(game), texture(tex), position(rec), death(false)
{
}
