#pragma once
#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include <SFML/Graphics.hpp>

class Plataforma {
private:
    sf::RectangleShape cuerpo;

public:
    Plataforma(float x, float y, float ancho, float alto);
    void dibujar(sf::RenderWindow& ventana);
    sf::FloatRect getBounds() { return cuerpo.getGlobalBounds(); }
};

#endif