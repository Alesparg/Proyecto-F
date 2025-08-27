#ifndef JUGADOR_H
#define JUGADOR_H

#include <SFML/Graphics.hpp>

class Jugador {
private:
    sf::RectangleShape shape;
    float velocidadVertical;
    float velocidadHorizontal;
    bool enElAire;
    const float GRAVEDAD = 0.3f;
    float velocidadMovimiento;

public:
    Jugador();
    void actualizar();
    void saltar();
    void dibujar(sf::RenderWindow& ventana);
    sf::FloatRect getBounds() const;
    void setVelocidadMovimiento(float nuevaVelocidad);
    sf::Vector2f getPosicion() const;
};

#endif
