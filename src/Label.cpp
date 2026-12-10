#include "Label.h"

Label::Label(Texture* texture, Rectangle position, GameState* state, int frame1,int frame2) : GameObject(state), texture(texture), position(position), Frame1(frame1),Frame2(frame2)
{
}

void Label::render() const
{
	texture->renderFrame(position.to_sdl(),Frame1,Frame2);
}
bool Label::update(float delta)
{
	return true;
}
void Label::Change(int pos,int pos2)
{
	this->Frame1 = pos;
	this->Frame2 = pos2;
}
void Label::EscribirDatos(std::ostream& archivo) const
{

}
