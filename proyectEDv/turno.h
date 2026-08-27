#ifndef TURNO_H
#define TURNNO_H

#include "structs.h"

class turno {
    std::string jugadorActual;
    bool yaReclamoUnidades;
    bool yaAtaco;
    bool yaFortifico;

    public:
    void iniciarTurno(const std::string &nombreJugador); 
    bool validarFaseUnidades( const std::string& nombreJugador)const;// el const afuera indica que no se modificiaran datos de la clase
    bool validarFaseAtaque(const std::string& nombreJugador)const;
    bool validarFaseFortificacion(const std::string& nombreJugador);
    void avanzarTurno(const std::vector<player>& listaJugadores);

};

#endif