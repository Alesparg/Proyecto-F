#ifndef SUELO_H
#define SUELO_H

#include <SFML/Graphics.hpp>

class Suelo {
private:
    sf::RectangleShape shape;
public:
    Suelo();
    void dibujar(sf::RenderWindow& ventana);
};

#endif
