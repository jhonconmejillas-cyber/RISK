#ifndef __TURNO_H__
#define __TURNO_H__

#include <string>
#include <vector>
#include "jugador.h"

// TAD Turno: controla el flujo de fases (obtener_unidades -> atacar -> fortificar)
// dentro del turno del jugador que está jugando en el momento.
class Turno {
    private:
        std::string jugadorActual;
        bool yaReclamoUnidades;
        bool yaAtaco;
        bool yaFortifico;

    public:
        Turno(); // Constructor: arranca sin jugador asignado y banderas en false

        // Reinicia las banderas del turno para el jugador indicado
        void iniciarTurno(std::string nombreJugador);

        // Verifica que sea el turno del jugador y que no haya reclamado unidades aún
        bool validarFaseUnidades(std::string nombreJugador);

        // Verifica que el jugador ya haya reclamado unidades antes de atacar
        bool validarFaseAtaque(std::string nombreJugador);

        // Verifica que el jugador ya haya atacado antes de fortificar
        bool validarFaseFortificacion(std::string nombreJugador);

        // Pasa el turno al siguiente jugador en el orden de la partida
        void avanzarTurno(std::vector<player> listaJugadores);

        // Operaciones auxiliares para marcar cada fase como completada
        void marcarUnidadesReclamadas();
        void marcarAtaco();
        void marcarFortificacion();

        std::string obtenerJugadorActual();
};

#endif