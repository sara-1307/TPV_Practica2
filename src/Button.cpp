#include "Button.h"
#include "EventHandler.h"
void Button::connect(Callback calback)
{
	callbacks.push_back(calback); 
}
void Button::ResaltarBoton() {
	if (!this->marcado)
	{
		this->position = this->position.scaled(1.2,1.2);
		this->marcado = true;
	}
}
void Button::DesmarcarBoton() {
	if (this->marcado) {
		this->position = this->position.scaled(0.85, 0.85);
		this->marcado = false;
	}
}
void Button::handleEvent(const SDL_Event& event)
{

	
	if ((position.isInside({ event.button.x, event.button.y })))
	{
		
		this->ResaltarBoton();
		if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
		{
			
			for (int i = 0; i < callbacks.size(); i++)
			{
				callbacks[i]();
			}
		}
	}
	else
	{
		this->DesmarcarBoton();
	}
	
	
}


Button::Button(Texture* texture, Rectangle position, GameState* state) : Label( texture, position,  state) , EventHandler()
{
	this->marcado = false;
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
