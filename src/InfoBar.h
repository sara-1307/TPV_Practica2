#pragma once
#include "Vidas.h"
#include "Puntuacion.h"
#include "SceneObject.h"
#include <vector>
#include <string>
using namespace std;

class InfoBar : public SceneObject
{
private:
	std::vector<Vidas> Lifes;
	std::vector<Puntuacion> Point;
	Texture* texVidas;     // para crear vidas nuevas desde update
	Texture* texPuntos;

public:
	InfoBar(Texture* texpunt, Texture* texvidas, Texture* texdance, int Arrows, string objetive, PlayState* game);
	void render() const override;
	bool update(float delta) override;
	bool hit(const Rectangle&) override { return false; }  // por si acaso, que no sea golpeable que ya veo que se lia
	void updatelife();
	void updatepoint(int point);
	void PuntosProsimoNivel(string objetive, Texture* texpunt);
	void EscribirDatos(std::ostream& archivo) const override;
};
