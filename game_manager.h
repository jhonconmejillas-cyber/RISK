#ifndef __GAME_MANAGER_H__
#define __GAME_MANAGER_H__

#include<vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include "territorio.h"
#include "jugador.h"
#include "turno.h"

class GameManager {
    private:
        std::vector<territory> territorios;
        std::vector<player> jugadores;
        bool juego_iniciado;
        Turno turno; // GameManager tiene un Turno (1 a 1), no sus operaciones

    public:
        GameManager(); // Constructor por defecto
        void inicializarTablero();
        Turno& geturno();
        bool readStartFile(std::string fileName);
        void deserializacion(std::string* buffer);
        void setTerritorios(std::vector<territory> t);
        void setJugadores(std::vector<player> p);
        // bool jugadorValido(const std::string& nombre);
        bool getJuegoIniciado();
        std::vector<player> getJugadores();
        std::vector<territory> getTerritorios();


};

#endif