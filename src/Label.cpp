#include "Label.h"

Label::Label( Texture* texture, Rectangle position, GameState* state)  : GameObject(state), texture(texture), position(position)
{
}

void Label::render() const
{
	texture->render(position.to_sdl());
}
bool Label::update(float delta)
{
	return true;
}
void Label::EscribirDatos(std::ostream& archivo) const
{

}
