#pragma once

#include "MobileObject.h"
#include <functional>
class Reward : public MobileObject
{
public:
    enum class Type
    {
        LEVEL_UP,
        EXTRA_ARROWS
    };

    using PowerUp = std::function<void()>;

private:
    int color;
    int FrameAnimation; // El  frame en el que estoy
    float TimeAnimation; // el tiempo de la animacion
    float TimeFrame; // el tiempo del frame
    Type type;
    PowerUp powerup;

public:
    Reward(Texture* tex, Rectangle rec, PlayState* game, int color, Point2D<> speed, PowerUp powerup, Type type);
    void render() const override;
    bool update(float delta) override;
    void EscribirDatos(std::ostream& archivo) const override;
    std::string estadoATexto(Type e) const;
    Reward(PlayState* game, std::istream& archivo, Texture* tex, int linea, PowerUp powerup, Type type);
    bool hit(const Rectangle& obj)  override;
};


