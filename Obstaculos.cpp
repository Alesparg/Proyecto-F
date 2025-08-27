#include "Obstaculo.h"

Obstaculo::Obstaculo(float x, float y) {
    shape.setSize(sf::Vector2f(30, 50));
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(x, y);
    velocidad = 0.75f; // Velocidad inicial de los obstáculos reducida a la mitad
    contado = false;  // Inicializamos como no contado
}

void Obstaculo::actualizar() {
    // Los obstáculos ya no se mueven
    // shape.move(-velocidad, 0);

    // Si el obstáculo se sale de la pantalla, lo reiniciamos en la derecha
    if (shape.getPosition().x < -30) {
        float nuevaX = 800 + rand() % 500;
        shape.setPosition(nuevaX, 300);
    }
}

void Obstaculo::dibujar(sf::RenderWindow& ventana) {
    ventana.draw(shape);
}

sf::FloatRect Obstaculo::getBounds() const {
    return shape.getGlobalBounds();
}

void Obstaculo::setVelocidad(float nuevaVelocidad) {
    velocidad = nuevaVelocidad;
}

float Obstaculo::getVelocidad() const {
    return velocidad;
}

sf::Vector2f Obstaculo::getPosicion() const {
    return shape.getPosition();
}

bool Obstaculo::haSidoContado() const {
    return contado;
}

void Obstaculo::marcarComoContado() {
    contado = true;
}