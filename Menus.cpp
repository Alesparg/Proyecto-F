#include "Menus.h"
#include <iostream>
#include <fstream>

Menu::Menu() : juegoIniciado(false), mostrarPuntuacion(false), puntuacionFinal(0) {
    inicializar();
    inicializarTextosGameOver();
}

Menu::~Menu() {
}

void Menu::inicializar() {
    try {
        // Verificar si el archivo de fuente existe
        std::string rutaFuente = "assets/Manrope-VariableFont_wght.ttf";
        std::ifstream archivo(rutaFuente);
        if (!archivo.good()) {
            std::cerr << "Error: No se encontró el archivo de fuente en: " << rutaFuente << std::endl;
            archivo.close();
            return;
        }
        archivo.close();

        // Cargar la fuente
        if (!fuente.loadFromFile(rutaFuente)) {
            std::cerr << "Error: No se pudo cargar la fuente Manrope desde: " << rutaFuente << std::endl;
            return;
        }

        // Configurar título
        titulo.setFont(fuente);
        titulo.setString("Juego de Vallas");
        titulo.setCharacterSize(60);
        titulo.setFillColor(sf::Color::Black);
        titulo.setStyle(sf::Text::Bold);
        
        // Centrar el título
        sf::FloatRect boundsTitulo = titulo.getLocalBounds();
        titulo.setPosition(400 - boundsTitulo.width / 2, 50);

        // Configurar texto de objetivo
        textoObjetivo.setFont(fuente);
        textoObjetivo.setString("Objetivo: Saltar la mayor cantidad de vallas");
        textoObjetivo.setCharacterSize(30);
        textoObjetivo.setFillColor(sf::Color::Black);
        sf::FloatRect boundsObjetivo = textoObjetivo.getLocalBounds();
        textoObjetivo.setPosition(400 - boundsObjetivo.width / 2, 150);

        // Configurar texto de controles
        textoControles.setFont(fuente);
        textoControles.setString("Controles: Se salta con ESPACIO");
        textoControles.setCharacterSize(30);
        textoControles.setFillColor(sf::Color::Black);
        sf::FloatRect boundsControles = textoControles.getLocalBounds();
        textoControles.setPosition(400 - boundsControles.width / 2, 200);

        // Configurar botón Jugar
        botonJugar.setSize(sf::Vector2f(200, 50));
        botonJugar.setFillColor(sf::Color(200, 200, 200));
        botonJugar.setPosition(300, 250);

        textoJugar.setFont(fuente);
        textoJugar.setString("Jugar");
        textoJugar.setCharacterSize(30);
        textoJugar.setFillColor(sf::Color::Black);
        sf::FloatRect boundsJugar = textoJugar.getLocalBounds();
        textoJugar.setPosition(
            botonJugar.getPosition().x + (botonJugar.getSize().x - boundsJugar.width) / 2,
            botonJugar.getPosition().y + (botonJugar.getSize().y - boundsJugar.height) / 2
        );

        // Configurar botón Salir
        botonSalir.setSize(sf::Vector2f(200, 50));
        botonSalir.setFillColor(sf::Color(200, 200, 200));
        botonSalir.setPosition(300, 320);

        textoSalir.setFont(fuente);
        textoSalir.setString("Salir");
        textoSalir.setCharacterSize(30);
        textoSalir.setFillColor(sf::Color::Black);
        sf::FloatRect boundsSalir = textoSalir.getLocalBounds();
        textoSalir.setPosition(
            botonSalir.getPosition().x + (botonSalir.getSize().x - boundsSalir.width) / 2,
            botonSalir.getPosition().y + (botonSalir.getSize().y - boundsSalir.height) / 2
        );

        std::cout << "Menú inicializado correctamente con la fuente Manrope" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error al inicializar el menú: " << e.what() << std::endl;
    }
}

void Menu::inicializarTextosGameOver() {
    // Configurar texto de puntuación
    textoPuntuacion.setFont(fuente);
    textoPuntuacion.setString("Puntaje: 0");
    textoPuntuacion.setCharacterSize(40);
    textoPuntuacion.setFillColor(sf::Color::Black);
    textoPuntuacion.setStyle(sf::Text::Bold);

    // Centrar el texto de puntuación
    sf::FloatRect boundsPuntuacion = textoPuntuacion.getLocalBounds();
    textoPuntuacion.setPosition(400 - boundsPuntuacion.width / 2, 150);
}

void Menu::mostrarPuntuacionFinal(int puntuacion) {
    puntuacionFinal = puntuacion;
    mostrarPuntuacion = true;
    
    textoPuntuacion.setString("Puntaje: " + std::to_string(puntuacion));
    // Centrar el texto de puntuación
    sf::FloatRect boundsPuntuacion = textoPuntuacion.getLocalBounds();
    textoPuntuacion.setPosition(400 - boundsPuntuacion.width / 2, 150);

    // Cambiar el texto del botón a "Jugar de nuevo"
    textoJugar.setString("Jugar de nuevo");
    // Centrar el texto en el botón
    sf::FloatRect boundsJugar = textoJugar.getLocalBounds();
    textoJugar.setPosition(
        botonJugar.getPosition().x + (botonJugar.getSize().x - boundsJugar.width) / 2,
        botonJugar.getPosition().y + (botonJugar.getSize().y - boundsJugar.height) / 2
    );
    
    resetearEstado();
}

void Menu::resetearEstado() {
    juegoIniciado = false;
}

void Menu::procesarEventos(sf::RenderWindow& ventana) {
    try {
        sf::Event evento;
        while (ventana.pollEvent(evento)) {
            if (evento.type == sf::Event::Closed) {
                ventana.close();
            }

            if (evento.type == sf::Event::MouseButtonPressed) {
                if (evento.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2i posicionMouse = sf::Mouse::getPosition(ventana);
                    sf::Vector2f posicionMouseMundo = ventana.mapPixelToCoords(posicionMouse);

                    // Verificar clic en botón Jugar
                    if (botonJugar.getGlobalBounds().contains(posicionMouseMundo)) {
                        juegoIniciado = true;
                        mostrarPuntuacion = false;
                    }
                    // Verificar clic en botón Salir
                    else if (botonSalir.getGlobalBounds().contains(posicionMouseMundo)) {
                        ventana.close();
                    }
                }
            }

            // Efecto hover en los botones
            if (evento.type == sf::Event::MouseMoved) {
                sf::Vector2i posicionMouse = sf::Mouse::getPosition(ventana);
                sf::Vector2f posicionMouseMundo = ventana.mapPixelToCoords(posicionMouse);

                // Efecto hover en botón Jugar
                if (botonJugar.getGlobalBounds().contains(posicionMouseMundo)) {
                    botonJugar.setFillColor(sf::Color(180, 180, 180));
                }
                else {
                    botonJugar.setFillColor(sf::Color(200, 200, 200));
                }

                // Efecto hover en botón Salir
                if (botonSalir.getGlobalBounds().contains(posicionMouseMundo)) {
                    botonSalir.setFillColor(sf::Color(180, 180, 180));
                }
                else {
                    botonSalir.setFillColor(sf::Color(200, 200, 200));
                }
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error al procesar eventos del menú: " << e.what() << std::endl;
    }
}

void Menu::renderizar(sf::RenderWindow& ventana) {
    try {
        ventana.clear(sf::Color::White);
        
        ventana.draw(titulo);
        
        // Solo mostrar textos de objetivo y controles en el menú inicial
        if (!mostrarPuntuacion) {
            ventana.draw(textoObjetivo);
            ventana.draw(textoControles);
        }
        
        ventana.draw(botonJugar);
        ventana.draw(textoJugar);
        ventana.draw(botonSalir);
        ventana.draw(textoSalir);

        if (mostrarPuntuacion) {
            ventana.draw(textoPuntuacion);
        }
        
        ventana.display();
    }
    catch (const std::exception& e) {
        std::cerr << "Error al renderizar el menú: " << e.what() << std::endl;
    }
}

bool Menu::estaJuegoIniciado() const {
    return juegoIniciado;
}