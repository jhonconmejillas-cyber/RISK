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
    int id;
    std::string color;
    int numero_unidades_total;
    std::vector<territory> territorios;
};

class GameManager{

    private:
        std::vector<territory> territorio;
        std::vector<player> jugadores;
        bool juego_iniciado = false;
    public:
        GameManager(); // Constructor por defecto
        void readStartFile(std::string fileName);
};


#endif