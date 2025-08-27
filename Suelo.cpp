#include "Suelo.h"

Suelo::Suelo() {
    shape.setSize(sf::Vector2f(800, 50));
    shape.setFillColor(sf::Color::Black);
    shape.setPosition(0, 350);
}

void Suelo::dibujar(sf::RenderWindow& ventana) {
    ventana.draw(shape);
}