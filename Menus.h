#pragma once
#include <SFML/Graphics.hpp>

class Menu {
private:
    sf::RenderWindow* ventana;
    sf::Font fuente;
    sf::Text titulo;
    sf::Text textoObjetivo;
    sf::Text textoControles;
    sf::RectangleShape botonJugar;
    sf::RectangleShape botonSalir;
    sf::Text textoJugar;
    sf::Text textoSalir;
    sf::Text textoPuntuacion;
    bool juegoIniciado;
    bool mostrarPuntuacion;
    int puntuacionFinal;

    void inicializar();
    void inicializarTextosGameOver();

public:
    Menu();
    ~Menu();
    void procesarEventos(sf::RenderWindow& ventana);
    void renderizar(sf::RenderWindow& ventana);
    bool estaJuegoIniciado() const;
    void mostrarPuntuacionFinal(int puntuacion);
    void resetearEstado();
};