#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <set>
#include <string>

class Juego {
private:
    sf::RenderWindow* ventana;
    sf::RectangleShape suelo;
    sf::Texture texturaJugador;
    sf::Texture texturaObstaculo;
    sf::Sprite jugador;
    std::vector<sf::Sprite> obstaculos;
    std::set<float> obstaculosContados;
    bool saltando;
    float velocidadSalto;
    float gravedad;
    int puntuacion;
    bool juegoTerminado;
    bool mostrarPuntuacion;
    sf::Clock reloj;
    int nivelDificultad;
    sf::View vista;
    int obstaculosSuperados;
    sf::Font* fuente;
    sf::Text textoContador;
    sf::Text textoGameOver;
    sf::Text textoPuntuacion;
    
    // Audio
    sf::SoundBuffer bufferSalto;
    sf::Sound sonidoSalto;
    sf::Music musicaFondo;

    void inicializarObstaculos();
    void inicializarContador();
    void inicializarTextosGameOver();
    void actualizarContador();
    void verificarColisiones();
    void incrementarDificultad();

public:
    Juego();
    ~Juego();
    void procesarEventos(sf::RenderWindow& ventana);
    void actualizar();
    void renderizar(sf::RenderWindow& ventana);
    bool estaTerminado() const;
    int getPuntuacionFinal() const;
    void iniciarJuego();
};