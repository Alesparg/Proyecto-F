#include "Plataforma.h"

Plataforma::Plataforma(float x, float y, float ancho, float alto) {
    cuerpo.setSize(sf::Vector2f(ancho, alto));
    cuerpo.setFillColor(sf::Color::Blue);
    cuerpo.setPosition(x, y);
}

void Plataforma::dibujar(sf::RenderWindow& ventana) {
    ventana.draw(cuerpo);
}