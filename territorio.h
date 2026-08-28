#ifndef __TERRITORIO_H__
#define __TERRITORIO_H__

#include<vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

// TAD Territorio 
struct territory {
    int id;                        // Código numérico del territorio
    std::string nombre;            // Nombre del lugar en el tablero
    int continente;                // Identificador del continente al que pertenece
    std::vector<int> vecinos;      // Ids de los territorios vecinos (adyacencia)
    std::string color;             // Color del jugador que ocupa actualmente el territorio
    int numero_unidades;           // Cantidad de unidades de infantería ubicadas en el territorio
};

#endif