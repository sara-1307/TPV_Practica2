#include "Button.h"
#include "EventHandler.h"
void Button::connect(Callback calback)
{
	callbacks.push_back(calback); 
}
void Button::handleEvent(const SDL_Event& event)
{
	if (event.type != SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		return; 
	}
	if (!(position.isInside({ event.button.x, event.button.y })))
	{
		return; 
	}
	for (int i = 0; i < callbacks.size(); i++)
	{
		callbacks[i](); 
	}
}


Button::Button(Texture* texture, Rectangle position, GameState* state) : Label( texture, position,  state) , EventHandler()
{

}

void Button::render() const
{
	if (texture != nullptr)
	{
		texture->render(position.to_sdl());
	}
}


bool Button::update(float delta)
{
	
	return true;
}
void Button::EscribirDatos(std::ostream& archivo) const 
{

}
