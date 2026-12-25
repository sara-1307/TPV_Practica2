#pragma once
#include "Label.h"
#include "EventHandler.h"
#include <vector>
#include <functional>
class Button : public Label, public  EventHandler // Preguntar a ruben cual de los constructores del padre se llama primero
{

public: 
	using Callback = std::function<void()>;
	void connect(Callback calback);
	void handleEvent(const SDL_Event& event) override;
	Button(Texture* texture, Rectangle position, GameState* state);
	void render()  const override;
	bool update(float delta) override; 
	void EscribirDatos(std::ostream& archivo) const override;
	void ResaltarBoton();
	void DesmarcarBoton();
private:
	std::vector<Callback> callbacks;
	bool marcado;
	Rectangle original; 
	
};

