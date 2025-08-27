#ifndef OBSTACULO_H
#define OBSTACULO_H

#include <SFML/Graphics.hpp>

class Obstaculo {
private:
    sf::RectangleShape shape;
    float velocidad;
    bool contado;  // Variable para saber si el obstáculo ya fue contado

public:
    Obstaculo(float x, float y);
    void actualizar();
    void dibujar(sf::RenderWindow& ventana);
    sf::FloatRect getBounds() const;
    void setVelocidad(float nuevaVelocidad);
    float getVelocidad() const;
    sf::Vector2f getPosicion() const;
    bool haSidoContado() const;  // Método para verificar si el obstáculo ya fue contado
    void marcarComoContado();    // Método para marcar el obstáculo como contado
};

#endif