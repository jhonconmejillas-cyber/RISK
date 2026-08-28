#ifndef __JUGADOR_H__
#define __JUGADOR_H__

#include<vector>
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

// TAD Jugador (struct de solo datos, según documento de diseño)
struct player {
    std::string nombre;               // Nombre del jugador (validado con nombreValido)
    std::string color;                // Color que distingue al jugador durante la partida
    int numero_unidades_total;        // Unidades de infantería iniciales (35/30/25/20)
};

#endif