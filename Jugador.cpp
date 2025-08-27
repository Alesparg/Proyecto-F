#include "Jugador.h"

Jugador::Jugador() {
    shape.setSize(sf::Vector2f(50, 50));
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(50, 300);
    velocidadVertical = 0.0f;
    velocidadHorizontal = 5.25f; // Velocidad inicial del movimiento horizontal
    enElAire = false;
    velocidadMovimiento = 5.25f; // Movimiento inicial
}

void Jugador::actualizar() {
    // Movimiento horizontal constante
    shape.move(velocidadMovimiento, 0);

    // Movimiento vertical (gravedad y salto)
    if (enElAire) {
        velocidadVertical += GRAVEDAD * 0.3f;
        shape.move(0, velocidadVertical);
    }
    else {
        // Movimiento vertical en el suelo
        shape.move(0, velocidadVertical);
        velocidadVertical = 0.0f;
    }

    // Asegurarse de que el jugador no se hunda en el suelo
    if (shape.getPosition().y >= 300) {
        shape.setPosition(shape.getPosition().x, 300);
        velocidadVertical = 0;
        enElAire = false;
    }
}

void Jugador::saltar() {
    if (!enElAire) {
        velocidadVertical = -5.0f; // Velocidad de salto vertical
        enElAire = true;
    }
}


void Jugador::dibujar(sf::RenderWindow& ventana) {
    ventana.draw(shape);
}

sf::FloatRect Jugador::getBounds() const {
    return shape.getGlobalBounds();
}

void Jugador::setVelocidadMovimiento(float nuevaVelocidad) {
    velocidadMovimiento = nuevaVelocidad;
}

sf::Vector2f Jugador::getPosicion() const {
    return shape.getPosition();
}