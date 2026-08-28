#include "turno.h"

Turno::Turno() {
    this->jugadorActual = "";
    this->yaReclamoUnidades = false;
    this->yaAtaco = false;
    this->yaFortifico = false;
}

void Turno::iniciarTurno(std::string nombreJugador) {
    this->jugadorActual = nombreJugador;
    this->yaReclamoUnidades = false;
    this->yaAtaco = false;
    this->yaFortifico = false;
}

bool Turno::validarFaseUnidades(std::string nombreJugador) {
    // Debe ser el turno del jugador y no haber reclamado unidades todavía
    if (nombreJugador != this->jugadorActual) {
        return false;
    }
    if (this->yaReclamoUnidades) {
        return false;
    }
    return true;
}

bool Turno::validarFaseAtaque(std::string nombreJugador) {
    // Debe ser el turno del jugador y ya haber reclamado unidades
    if (nombreJugador != this->jugadorActual) {
        return false;
    }
    if (!this->yaReclamoUnidades) {
        return false;
    }
    return true;
}

bool Turno::validarFaseFortificacion(std::string nombreJugador) {
    // Debe ser el turno del jugador y ya haber atacado
    if (nombreJugador != this->jugadorActual) {
        return false;
    }
    if (!this->yaAtaco) {
        return false;
    }
    return true;
}

void Turno::avanzarTurno(std::vector<player> listaJugadores) {
    int indiceActual = -1;
    for (int i = 0; i < (int)listaJugadores.size(); i++) {
        if (listaJugadores[i].nombre == this->jugadorActual) {
            indiceActual = i;
            break;
        }
    }
    if (indiceActual == -1 || listaJugadores.empty()) {
        return; // jugador actual no encontrado, no se puede avanzar
    }
    int siguiente = (indiceActual + 1) % (int)listaJugadores.size();
    this->iniciarTurno(listaJugadores[siguiente].nombre);
}

void Turno::marcarUnidadesReclamadas() {
    this->yaReclamoUnidades = true;
}

void Turno::marcarAtaco() {
    this->yaAtaco = true;
}

void Turno::marcarFortificacion() {
    this->yaFortifico = true;
}

std::string Turno::obtenerJugadorActual() {
    return this->jugadorActual;
}