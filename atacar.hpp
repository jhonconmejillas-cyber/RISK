#ifndef __ATACAR_HPP__
#define __ATACAR_HPP__

#include <vector>
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "territorio.h"
#include "jugador.h"
#include "game_manager.h"

// Función auxiliar: Buscar territorio por ID (búsqueda lineal, O(n))
territory* buscarTerritorioPorID(int id, std::vector<territory>& territorios) {
    for (int i = 0; i < (int)territorios.size(); i++) {
        if (territorios[i].id == id) {
            return &territorios[i];
        }
    }
    return nullptr;
}

// Función auxiliar: Verificar si dos territorios son vecinos
bool sonVecinos(int territorio1, int territorio2, std::vector<territory>& territorios) {
    territory* t1 = buscarTerritorioPorID(territorio1, territorios);
    if (t1 == nullptr) return false;

    for (int vecino : t1->vecinos) {
        if (vecino == territorio2) {
            return true;
        }
    }
    return false;
}

// Función auxiliar: Lanzar un dado (1-6)
int lanzarDado() {
    return (rand() % 6) + 1;
}

// Función auxiliar: Lanzar múltiples dados y retornarlos ordenados de mayor a menor
std::vector<int> lanzarDados(int cantidad) {
    std::vector<int> dados;
    for (int i = 0; i < cantidad; i++) {
        dados.push_back(lanzarDado());
    }
    std::sort(dados.rbegin(), dados.rend());
    return dados;
}

// Función auxiliar: Mostrar dados
void mostrarDados(std::string tipo, std::vector<int>& dados) {
    std::cout << tipo << ": ";
    for (int d : dados) {
        std::cout << d << " ";
    }
    std::cout << std::endl;
}

// Función auxiliar: Territorio pertenece a jugador
bool territorioPerteneceAJugador(int territorioID, std::string colorJugador,
                                  std::vector<territory>& territorios) {
    territory* t = buscarTerritorioPorID(territorioID, territorios);
    if (t == nullptr) return false;
    return t->color == colorJugador && t->numero_unidades > 0;
}

// Función auxiliar: Obtener color del jugador por nombre
std::string obtenerColorJugador(std::string nombre_jugador, const std::vector<player>& jugadores) {
    for (player p : jugadores) {
        if (p.nombre == nombre_jugador) {
            return p.color;
        }
    }
    return "";
}

// Función auxiliar: Ejecuta una ronda de batalla (3 dados atacante vs 2 dados
// defensor) y descuenta las unidades correspondientes. Devuelve la cantidad
// de unidades que perdió cada lado en esta ronda.
void jugarRondaBatalla(territory* t_origen, territory* t_destino, bool mostrarEnPantalla = true) {
    std::vector<int> dados_atacante = lanzarDados(3);
    std::vector<int> dados_defensor = lanzarDados(2);

    if (mostrarEnPantalla) {
        std::cout << "\n--- Ronda de batalla ---" << std::endl;
        mostrarDados("Dados del atacante", dados_atacante);
        mostrarDados("Dados del defensor", dados_defensor);
    }

    if (dados_atacante[0] > dados_defensor[0]) {
        if (mostrarEnPantalla) std::cout << dados_atacante[0] << " > " << dados_defensor[0] << " => " << t_destino->nombre << " pierde 1 unidad." << std::endl;
        t_destino->numero_unidades--;
    } else {
        if (mostrarEnPantalla) std::cout << dados_atacante[0] << " <= " << dados_defensor[0] << " => " << t_origen->nombre << " pierde 1 unidad." << std::endl;
        t_origen->numero_unidades--;
    }

    if (dados_atacante.size() >= 2 && dados_defensor.size() >= 2) {
        if (dados_atacante[1] > dados_defensor[1]) {
            if (mostrarEnPantalla) std::cout << dados_atacante[1] << " > " << dados_defensor[1] << " => " << t_destino->nombre << " pierde 1 unidad." << std::endl;
            t_destino->numero_unidades--;
        } else {
            if (mostrarEnPantalla) std::cout << dados_atacante[1] << " <= " << dados_defensor[1] << " => " << t_origen->nombre << " pierde 1 unidad." << std::endl;
            t_origen->numero_unidades--;
        }
    }
}

// FUNCIÓN PRINCIPAL DEL COMANDO ATACAR
void comandoAtacar(std::string nombre_jugador, GameManager& juego) {

    // 1. VALIDACIONES INICIALES
    if (!juego.getJuegoIniciado()) {
        std::cout << "(Juego no inicializado) Esta partida no ha sido inicializada correctamente." << std::endl;
        return;
    }

    if (juego.geturno().obtenerJugadorActual() != nombre_jugador) {
        std::cout << "(Jugador fuera de turno) No es el turno del jugador " << nombre_jugador << "." << std::endl;
        return;
    }

    if (!juego.geturno().validarFaseAtaque(nombre_jugador)) {
        std::cout << "(Jugador no ha ubicado unidades) El jugador " << nombre_jugador << " no ha ejecutado el comando obtener_unidades." << std::endl;
        return;
    }

    std::string colorJugador = obtenerColorJugador(nombre_jugador, juego.getJugadores());
    if (colorJugador == "") {
        std::cout << "(Jugador no válido) El jugador " << nombre_jugador << " no forma parte de esta partida." << std::endl;
        return;
    }

    std::vector<territory> territorios = juego.getTerritorios();

    // 2. BUCLE PRINCIPAL DEL ATAQUE
    bool continuar_atacando = true;

    while (continuar_atacando) {
        int territorio_origen, territorio_destino;

        // Mostrar territorios disponibles del jugador
        std::cout << "\nTerrritorios disponibles para atacar:" << std::endl;
        for (territory t : territorios) {
            if (t.color == colorJugador && t.numero_unidades > 0) {
                std::cout << "ID: " << t.id << " (" << t.nombre << ") - Unidades: " << t.numero_unidades << std::endl;
            }
        }

        // Pedir territorio origen
        std::cout << "\n¿Desde cuál territorio atacas? (ID): ";
        std::cin >> territorio_origen;

        // Validar territorio origen
        if (!territorioPerteneceAJugador(territorio_origen, colorJugador, territorios)) {
            std::cout << "Ese territorio no te pertenece o no tiene unidades." << std::endl;
            continue;
        }

        // Mostrar territorios vecinos enemigos
        territory* t_origen = buscarTerritorioPorID(territorio_origen, territorios);
        std::cout << "\nTerritorios vecinos a " << t_origen->nombre << " (enemigos):" << std::endl;
        for (int vecino_id : t_origen->vecinos) {
            territory* vecino = buscarTerritorioPorID(vecino_id, territorios);
            if (vecino != nullptr && vecino->color != colorJugador) {
                std::cout << "ID: " << vecino->id << " (" << vecino->nombre << ") - Dueño: "
                          << vecino->color << " - Unidades: " << vecino->numero_unidades << std::endl;
            }
        }

        // Pedir territorio destino
        std::cout << "\n¿A cuál territorio atacas? (ID): ";
        std::cin >> territorio_destino;

        // Validar territorio destino
        if (!sonVecinos(territorio_origen, territorio_destino, territorios)) {
            std::cout << "Ese territorio no es vecino." << std::endl;
            continue;
        }

        territory* t_destino = buscarTerritorioPorID(territorio_destino, territorios);
        if (t_destino == nullptr) {
            std::cout << "Territorio no encontrado." << std::endl;
            continue;
        }

        if (t_destino->color == colorJugador) {
            std::cout << "Ese territorio ya te pertenece." << std::endl;
            continue;
        }

        // 3. BUCLE DE BATALLA
        bool batalla_terminada = false;

        while (!batalla_terminada) {
            jugarRondaBatalla(t_origen, t_destino);

            std::cout << t_origen->nombre << ": " << t_origen->numero_unidades << " unidades | "
                      << t_destino->nombre << ": " << t_destino->numero_unidades << " unidades" << std::endl;

            // Verificar si se conquistó el territorio
            if (t_destino->numero_unidades == 0) {
                std::cout << "\n¡" << t_destino->nombre << " ha sido conquistado!" << std::endl;
                t_destino->color = colorJugador;

                int unidades_a_mover;
                std::cout << "¿Cuántas unidades deseas mover a " << t_destino->nombre << "? ";
                std::cin >> unidades_a_mover;

                if (unidades_a_mover > 0 && unidades_a_mover <= t_origen->numero_unidades) {
                    t_origen->numero_unidades -= unidades_a_mover;
                    t_destino->numero_unidades = unidades_a_mover;
                    batalla_terminada = true;
                } else {
                    std::cout << "Cantidad de unidades inválida." << std::endl;
                }
            } else {
                // Preguntar si continúa atacando este territorio
                char respuesta;
                std::cout << "\n¿Continuar atacando " << t_destino->nombre << "? (s/n): ";
                std::cin >> respuesta;
                if (respuesta != 's' && respuesta != 'S') {
                    batalla_terminada = true;
                }
            }
        }

        // Preguntar si continúa atacando en general
        char seguir;
        std::cout << "\n¿Deseas continuar atacando? (s/n): ";
        std::cin >> seguir;
        if (seguir != 's' && seguir != 'S') {
            continuar_atacando = false;
        }
    }

    // Actualizar territorios en GameManager
    juego.setTerritorios(territorios);

    // Marcar como atacado
    juego.geturno().marcarAtaco();

    std::cout << "(Comando correcto) El jugador " << nombre_jugador << " ha terminado de atacar." << std::endl;
}

#endif
