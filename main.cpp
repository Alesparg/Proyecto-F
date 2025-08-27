#include "Juego.h"
#include "Menus.h"
#include <iostream>

int main() {
    sf::RenderWindow* ventana = nullptr;
    Menu* menu = nullptr;
    Juego* juego = nullptr;

    try {
        // Crear la ventana principal
        ventana = new sf::RenderWindow(sf::VideoMode(800, 400), "El Saltador de Vallas");
        if (!ventana || !ventana->isOpen()) {
            std::cerr << "Error: No se pudo crear la ventana" << std::endl;
            return 1;
        }

        ventana->setFramerateLimit(60);  // Limitar FPS para estabilidad
        ventana->setVerticalSyncEnabled(true);  // Habilitar sincronización vertical

        // Crear el menú
        menu = new Menu();
        if (!menu) {
            std::cerr << "Error: No se pudo crear el menú" << std::endl;
            return 1;
        }

        // Bucle principal
        while (ventana && ventana->isOpen()) {
            try {
                if (!juego) {
                    // Estamos en el menú
                    if (menu) {
                        menu->procesarEventos(*ventana);
                        menu->renderizar(*ventana);

                        if (menu->estaJuegoIniciado()) {
                            // Crear nuevo juego
                            juego = new Juego();
                            if (!juego) {
                                std::cerr << "Error: No se pudo crear el juego" << std::endl;
                                continue;
                            }
                        }
                    }
                }
                else {
                    // Estamos en el juego
                    if (juego->estaTerminado()) {
                        // Obtener la puntuación final y mostrarla en el menú
                        menu->mostrarPuntuacionFinal(juego->getPuntuacionFinal());

                        // Limpiar el juego actual
                        delete juego;
                        juego = nullptr;
                    }
                    else {
                        // Actualizar y renderizar el juego
                        juego->procesarEventos(*ventana);
                        juego->actualizar();
                        juego->renderizar(*ventana);
                    }
                }

                // Verificar si el menú indica que se debe iniciar un nuevo juego
                if (menu && menu->estaJuegoIniciado() && !juego) {
                    // Crear nuevo juego
                    juego = new Juego();
                    if (!juego) {
                        std::cerr << "Error: No se pudo crear el juego" << std::endl;
                        continue;
                    }
                }
            }
            catch (const std::exception& e) {
                std::cerr << "Error en el bucle principal: " << e.what() << std::endl;
                if (juego) {
                    delete juego;
                    juego = nullptr;
                }
            }
        }

        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error fatal: " << e.what() << std::endl;
        return 1;
    }
    catch (...) {
        std::cerr << "Error desconocido" << std::endl;
        return 1;
    }

    // Limpiar recursos
    if (juego) {
        delete juego;
        juego = nullptr;
    }
    if (menu) {
        delete menu;
        menu = nullptr;
    }
    if (ventana) {
        ventana->close();
        delete ventana;
        ventana = nullptr;
    }

    return 0;
}