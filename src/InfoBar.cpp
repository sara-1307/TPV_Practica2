#include "InfoBar.h"
#include "Puntuacion.h"
#include "PlayState.h"

InfoBar::InfoBar(Texture* texpunt, Texture* texvidas, Texture* texdance, int flechas, string objetivo, PlayState* game) : SceneObject(texpunt, Rectangle(Point2D<>(0, 0), PlayState::WINDOW_WIDTH, 60), game)
, texVidas(texvidas), texPuntos(texpunt)
{
	for (int i = 0; i < flechas; i++)
	{
		Rectangle pos(Point2D<>(20 + i * 35, 20), 30, 30);
		Lifes.push_back(Vidas(texvidas, pos, game));
	}
	for (int i = 0; i < objetivo.size(); i++)
	{
		Rectangle pos(Point2D<>(650 + i * 30, 20), 25, 35);
		Point.push_back(Puntuacion(texpunt, pos, game));
		Point.back().Change(0);
	}
}


void InfoBar::EscribirDatos(std::ostream& archivo) const
{

}

bool InfoBar::update(float delta)
{
	// el polimorfismo tiene su encanto la verdad
	updatepoint(getState()->getPuntuacion());

	int arrows = getState()->getArrows();
	while ((int)Lifes.size() < arrows)
	{
		int i = Lifes.size();
		Rectangle pos(Point2D<>(20 + i * 35, 20), 30, 30);
		Lifes.push_back(Vidas(texVidas, pos, getState()));
	}
	while ((int)Lifes.size() > arrows)
		Lifes.pop_back();

	return true;
}
void InfoBar::render() const
{
	for (int i = 0; i < Lifes.size();i++)
	{
		Lifes[i].render();
	}
	for (int i = 0; i < Point.size();i++)
	{
		Point[i].render();
	}
	
}

void InfoBar::updatelife()
{
	if (!Lifes.empty())
	{
		Lifes.pop_back();
	}
}
void InfoBar::updatepoint(int point)
{
	int numero = point;

	for (int i = Point.size() - 1; i >= 0; i--)
	{
		int digito = numero % 10;
		Point[i].Change(digito);
		numero /= 10;
	}
}
void InfoBar::PuntosProsimoNivel(string objetive, Texture* texpunt)
{
	while (Point.size() < objetive.size())
	{
		int i = Point.size();
		Rectangle pos(Point2D<>(650 + i * 30, 20), 25, 35);

		Point.emplace_back(texpunt, pos, static_cast<PlayState*>(state));
		Point.back().Change(0);
	}

	while (Point.size() > objetive.size())
	{
		Point.pop_back();
	}

	updatepoint(0);
}


