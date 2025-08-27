#include "Juego.h"
#include <iostream>
#include <fstream>

Juego::Juego() : nivelDificultad(1), obstaculosSuperados(0), juegoTerminado(false), mostrarPuntuacion(false), fuente(nullptr), saltando(false), velocidadSalto(0), gravedad(0.5f), puntuacion(0) {
    // Inicializamos la vista con el tamaño de la ventana
    vista.setSize(800, 600);
    vista.setCenter(400, 300);

    // Cargar la textura del jugador
    if (!texturaJugador.loadFromFile("assets/saltador de vallas.jpg")) {
        std::cerr << "Error al cargar la imagen del jugador" << std::endl;
    }

    // Cargar la textura del obstáculo
    if (!texturaObstaculo.loadFromFile("assets/valla.jpg")) {
        std::cerr << "Error al cargar la imagen de la valla" << std::endl;
    }

    // Cargar el sonido de salto
    if (!bufferSalto.loadFromFile("assets/golpe-seco.wav")) {
        std::cerr << "Error al cargar el sonido de salto" << std::endl;
    }
    sonidoSalto.setBuffer(bufferSalto);
    sonidoSalto.setVolume(70.0f);

    // Cargar la música de fondo
    if (!musicaFondo.openFromFile("assets/video-game-boss-fiight-259885 (online-audio-converter.com).wav")) {
        std::cerr << "Error al cargar la música de fondo" << std::endl;
    }
    musicaFondo.setVolume(30.0f); // Ajustar el volumen al 30%
    musicaFondo.setLoop(true); // Repetir la música continuamente
    musicaFondo.play(); // Iniciar la música inmediatamente

    // Configurar el sprite del jugador
    jugador.setTexture(texturaJugador);
    float escalaX = 150.0f / texturaJugador.getSize().x;
    float escalaY = 150.0f / texturaJugador.getSize().y;
    jugador.setScale(escalaX, escalaY);
    jugador.setPosition(100, 450);

    // Configurar el suelo
    suelo.setSize(sf::Vector2f(10000, 100));
    suelo.setPosition(-1000, 600);
    suelo.setFillColor(sf::Color(150, 75, 0));

    // Inicializar el contador y textos
    inicializarContador();
    inicializarTextosGameOver();
    
    // Inicializar obstáculos al final
    inicializarObstaculos();
}

Juego::~Juego() {
    if (fuente) {
        delete fuente;
        fuente = nullptr;
    }
}

void Juego::inicializarObstaculos() {
    float posicionJugadorX = jugador.getPosition().x;
    // Generamos obstáculos iniciales
    for (int i = 0; i < 5; i++) {
        sf::Sprite obstaculo;
        obstaculo.setTexture(texturaObstaculo);
        
        // Ajustar el tamaño de la valla
        float escalaX = 60.0f / texturaObstaculo.getSize().x;
        float escalaY = 80.0f / texturaObstaculo.getSize().y;
        obstaculo.setScale(escalaX, escalaY);
        
        obstaculo.setPosition(posicionJugadorX + 900 + (i * 600), 520);  // Ajustamos Y para que quede sobre el suelo
        obstaculos.push_back(obstaculo);
    }
}

void Juego::inicializarContador() {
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

        // Crear y cargar la fuente Manrope
        fuente = new sf::Font();
        if (!fuente->loadFromFile(rutaFuente)) {
            std::cerr << "Error: No se pudo cargar la fuente Manrope desde: " << rutaFuente << std::endl;
            if (fuente) {
                delete fuente;
                fuente = nullptr;
            }
            return;
        }

        // Configurar el texto del contador
        textoContador.setFont(*fuente);
        textoContador.setString("Obstaculos: 0");
        textoContador.setCharacterSize(40); // Aumentamos el tamaño de la fuente
        textoContador.setFillColor(sf::Color::Black);
        textoContador.setStyle(sf::Text::Bold);
        textoContador.setPosition(400, 20); // Posición más centrada

        std::cout << "Contador inicializado correctamente con la fuente Manrope" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error al inicializar el contador: " << e.what() << std::endl;
        if (fuente) {
            delete fuente;
            fuente = nullptr;
        }
    }
}

void Juego::actualizarContador() {
    if (fuente) {  // Solo actualizamos si la fuente está disponible
        try {
            textoContador.setString("Obstaculos: " + std::to_string(obstaculosSuperados));
        }
        catch (const std::exception& e) {
            std::cerr << "Error al actualizar el contador: " << e.what() << std::endl;
        }
    }
}

void Juego::procesarEventos(sf::RenderWindow& ventana) {
    sf::Event evento;
    while (ventana.pollEvent(evento)) {
        if (evento.type == sf::Event::Closed) {
            ventana.close();
        }

        if (evento.type == sf::Event::KeyPressed) {
            if (evento.key.code == sf::Keyboard::Space && !saltando) {
                saltando = true;
                velocidadSalto = 15.0f;
                sonidoSalto.play();
            }
            else if (evento.key.code == sf::Keyboard::Escape) {
                juegoTerminado = true;
                musicaFondo.stop();
            }
        }
    }
}

void Juego::actualizar() {
    if (!juegoTerminado) {
        float velocidadBase = 5.0f;
        // Aumentar la velocidad cada 5 obstáculos (de 5 a 7, de 7 a 9)
        float nivel = (float)(obstaculosSuperados / 5);
        float velocidadActual = velocidadBase;
        
        if (nivel >= 1) {
            velocidadActual = 7.0f;  // Primera mejora de velocidad
        }
        if (nivel >= 2) {
            velocidadActual = 9.0f;  // Segunda mejora de velocidad (máxima)
        }
        // No aumentamos más la velocidad después de 9

        // Mover el jugador hacia la derecha con la velocidad actualizada
        jugador.move(velocidadActual, 0);

        // Actualizar el salto
        if (saltando) {
            jugador.move(0, -velocidadSalto);
            velocidadSalto -= gravedad;

            // Verificar si el jugador ha aterrizado
            if (jugador.getPosition().y >= 450) {
                jugador.setPosition(jugador.getPosition().x, 450);
                saltando = false;
                velocidadSalto = 0;
            }
        }

        // Generar más suelo si es necesario
        float posicionJugadorX = jugador.getPosition().x;
        float anchoSuelo = suelo.getSize().x;
        float posicionSueloX = suelo.getPosition().x;

        // Si el jugador está cerca del final del suelo actual, generar más suelo
        if (posicionJugadorX > posicionSueloX + anchoSuelo - 1000) {
            suelo.setSize(sf::Vector2f(anchoSuelo + 1000, 100));
        }

        // Actualizar obstáculos
        auto it = obstaculos.begin();
        while (it != obstaculos.end()) {
            // Si el jugador pasó el obstáculo y no ha sido contado antes
            if (jugador.getPosition().x > it->getPosition().x + it->getGlobalBounds().width) {
                // Verificar si este obstáculo ya fue contado
                if (obstaculosContados.find(it->getPosition().x) == obstaculosContados.end()) {
                    obstaculosSuperados++;
                    actualizarContador();
                    // Marcar este obstáculo como contado
                    obstaculosContados.insert(it->getPosition().x);
                }
            }

            // Eliminar obstáculos que quedaron muy atrás
            if (it->getPosition().x < jugador.getPosition().x - 1000) {
                obstaculosContados.erase(it->getPosition().x);
                it = obstaculos.erase(it);
            }
            else {
                ++it;
            }
        }

        // Generar nuevos obstáculos si es necesario
        if (!obstaculos.empty()) {
            float ultimaPosicionX = obstaculos.back().getPosition().x;
            if (ultimaPosicionX < jugador.getPosition().x + 2000) {
                // Distancia base de 600 unidades más 200 unidades adicionales cada 10 obstáculos
                // con un máximo de 1000 unidades
                float distanciaBase = 600.0f;
                float distanciaAdicional = (float)(obstaculosSuperados / 10) * 200.0f;
                float distanciaEntreObstaculos = distanciaBase + distanciaAdicional;
                
                // Limitar la distancia máxima a 1000 unidades
                if (distanciaEntreObstaculos > 1000.0f) {
                    distanciaEntreObstaculos = 1000.0f;
                }
                
                for (int i = 0; i < 3; i++) {
                    sf::Sprite nuevoObstaculo;
                    nuevoObstaculo.setTexture(texturaObstaculo);
                    
                    float escalaX = 60.0f / texturaObstaculo.getSize().x;
                    float escalaY = 80.0f / texturaObstaculo.getSize().y;
                    nuevoObstaculo.setScale(escalaX, escalaY);
                    
                    nuevoObstaculo.setPosition(ultimaPosicionX + distanciaEntreObstaculos + (i * distanciaEntreObstaculos), 520);
                    obstaculos.push_back(nuevoObstaculo);
                }
            }
        }

        verificarColisiones();
    }
}

void Juego::renderizar(sf::RenderWindow& ventana) {
    try {
        if (!juegoTerminado) {
            ventana.clear(sf::Color::White);

            // Guardar la vista original
            sf::View vistaOriginal = ventana.getView();

            // Actualizar la vista para seguir al jugador
            vista.setCenter(jugador.getPosition().x + 400, 400);
            ventana.setView(vista);

            // Dibujar elementos del juego
            ventana.draw(suelo);
            ventana.draw(jugador);
            for (const auto& obstaculo : obstaculos) {
                ventana.draw(obstaculo);
            }

            // Restaurar la vista original para el contador
            ventana.setView(vistaOriginal);

            // Dibujar el contador en una posición fija
            if (fuente) {
                // Asegurarnos de que el contador esté en la parte superior de la ventana
                textoContador.setPosition(20, 20); // Posición fija en la esquina superior izquierda
                ventana.draw(textoContador);
            }
        }

        ventana.display();
    }
    catch (const std::exception& e) {
        std::cerr << "Error al renderizar: " << e.what() << std::endl;
    }
}

void Juego::verificarColisiones() {
    if (!juegoTerminado) {
        sf::FloatRect jugadorBounds = jugador.getGlobalBounds();
        // Ajustar el área de colisión del jugador para ser más precisa
        jugadorBounds.width *= 0.8f;  // Reducir el ancho del área de colisión al 80%
        jugadorBounds.height *= 0.8f; // Reducir el alto del área de colisión al 80%
        jugadorBounds.left += jugador.getGlobalBounds().width * 0.1f; // Centrar el área de colisión
        jugadorBounds.top += jugador.getGlobalBounds().height * 0.1f;

        for (const auto& obstaculo : obstaculos) {
            sf::FloatRect obstaculoBounds = obstaculo.getGlobalBounds();
            // Ajustar el área de colisión del obstáculo
            obstaculoBounds.width *= 0.8f;
            obstaculoBounds.height *= 0.8f;
            obstaculoBounds.left += obstaculo.getGlobalBounds().width * 0.1f;
            obstaculoBounds.top += obstaculo.getGlobalBounds().height * 0.1f;

            if (jugadorBounds.intersects(obstaculoBounds)) {
                juegoTerminado = true;
                mostrarPuntuacion = true;
                if (fuente) {
                    textoPuntuacion.setString("Puntaje: " + std::to_string(obstaculosSuperados));
                    sf::FloatRect boundsPuntuacion = textoPuntuacion.getLocalBounds();
                    textoPuntuacion.setPosition(400 - boundsPuntuacion.width / 2, 250);
                }
                return;
            }
        }
    }
}

void Juego::incrementarDificultad() {
    nivelDificultad++;
    // Ya no generamos obstáculos aquí, se generan continuamente en actualizar
}

bool Juego::estaTerminado() const {
    return juegoTerminado;
}

void Juego::inicializarTextosGameOver() {
    if (fuente) {
        // Configurar texto Game Over
        textoGameOver.setFont(*fuente);
        textoGameOver.setString("GAME OVER");
        textoGameOver.setCharacterSize(60);
        textoGameOver.setFillColor(sf::Color::Red);
        textoGameOver.setStyle(sf::Text::Bold);

        // Centrar el texto Game Over
        sf::FloatRect boundsGameOver = textoGameOver.getLocalBounds();
        textoGameOver.setPosition(400 - boundsGameOver.width / 2, 150);

        // Configurar texto de puntuación
        textoPuntuacion.setFont(*fuente);
        textoPuntuacion.setString("Puntuación: 0");
        textoPuntuacion.setCharacterSize(40);
        textoPuntuacion.setFillColor(sf::Color::Black);
        textoPuntuacion.setStyle(sf::Text::Bold);

        // Centrar el texto de puntuación
        sf::FloatRect boundsPuntuacion = textoPuntuacion.getLocalBounds();
        textoPuntuacion.setPosition(400 - boundsPuntuacion.width / 2, 250);
    }
}

int Juego::getPuntuacionFinal() const {
    return obstaculosSuperados;
}

void Juego::iniciarJuego() {
    juegoTerminado = false;
    mostrarPuntuacion = false;
    obstaculosSuperados = 0;
    actualizarContador();
    
    // Asegurarse de que la música esté reproduciéndose
    if (musicaFondo.getStatus() != sf::Music::Playing) {
        musicaFondo.play();
    }
}