#ifndef __STRUCTS__H__
#define __STRUCTS__H__

#include<vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>



struct territory{
    int id;
    std::string color;
    int numero_unidades;
};

struct player{
    std::string nombre;
    std::string color;
    int numero_unidades_total;
};

class GameManager{

    private:
        std::vector<territory> territorios;
        std::vector<player> jugadores;
        bool juego_iniciado = false;
    public:
        GameManager(); // Constructor por defecto
        bool readStartFile(std::string fileName);
        void deserializacion(std::string * buffer);
        void setTerritorios(std::vector<territory> t);
        void setJugadores(std::vector<player> p);
        // bool jugadorValido(const std::string& nombre);
        bool getJuegoIniciado();
        std::vector<player> getJugadores();
        std::vector<territory> getTerritorios();

};

#endif