/*
  ---------------------------------------------------------------------------
  Nombre del archivo: test_atacar.cxx

  Descripcion:
  Programa de prueba para el comando "atacar" de Risk. Mide el tiempo de
  ejecucion (con std::chrono) de los dos algoritmos que usa ese comando:

    1) buscarTerritorioPorID: busqueda LINEAL de un territorio dentro del
       vector de territorios (estructura lineal). Se busca siempre el ULTIMO
       id del vector, que es el peor caso para una busqueda lineal (O(n)).

    2) jugarRondaBatalla: una ronda de batalla (3 dados atacante vs 2 dados
       defensor + comparacion). Se repite <num_rondas> veces sobre dos
       territorios con ejercitos grandes para que ninguno se quede sin
       unidades durante la prueba.

  Estas dos funciones son EXACTAMENTE las mismas que usa comandoAtacar() en
  atacar.hpp dentro del programa interactivo (main.cpp); aqui se llaman
  directamente, sin pasar por cin, para poder medirlas de forma automatica.

  Uso desde consola:
    ./test_atacar <num_territorios> <num_rondas> [caso_busqueda]

  caso_busqueda (opcional, por defecto 2):
    1 = MEJOR caso: se busca el id=1 (primer elemento del vector)
    2 = PEOR  caso: se busca el id=num_territorios (ultimo elemento)

  La busqueda se repite muchas veces internamente (REPS) y se reporta el
  tiempo PROMEDIO por busqueda, para reducir el ruido de una sola medicion.

  Salida (una linea, formato CSV separado por ';'):
    num_territorios;num_rondas;caso_busqueda;encontrado;tiempo_busqueda_ns;tiempo_batalla_ns
  ---------------------------------------------------------------------------
*/

#include <cstdlib>
#include <iostream>
#include <chrono>
#include <vector>
#include <string>

#include "territorio.h"
#include "jugador.h"
#include "turno.h"
#include "game_manager.hpp"
#include "turno.hpp"
#include "atacar.hpp"

// -------------------------------------------------------------------------
int main(int argc, char* argv[])
{
  if (argc < 3)
  {
    std::cerr
      << "Uso: " << argv[0]
      << " <num_territorios> <num_rondas>" << std::endl;
    return (-1);
  } // fi

  int num_territorios = std::atoi(argv[1]);
  int num_rondas = std::atoi(argv[2]);
  int caso_busqueda = (argc >= 4) ? std::atoi(argv[3]) : 2; // 1=mejor caso, 2=peor caso

  if (num_territorios <= 0 || num_rondas <= 0)
  {
    std::cerr << "Error: num_territorios y num_rondas deben ser mayores que cero." << std::endl;
    return (-1);
  } // fi

  // ---------------------------------------------------------------
  // Construir un vector sintetico de num_territorios territorios,
  // usando el mismo TAD 'territory' (struct) que usa el juego real.
  // ---------------------------------------------------------------
  std::vector<territory> territorios;
  territorios.reserve(num_territorios);
  for (int i = 1; i <= num_territorios; ++i)
  {
    territory t;
    t.id = i;
    t.nombre = "T" + std::to_string(i);
    t.continente = 0;
    t.vecinos = {};
    t.color = "gris";
    t.numero_unidades = 1;
    territorios.push_back(t);
  } // rof

  int id_buscado = (caso_busqueda == 1) ? 1 : num_territorios; // mejor caso: id=1 (primer elemento) | peor caso: ultimo elemento

  // --- Medicion 1: busqueda lineal de un territorio ---
  // Una sola llamada a buscarTerritorioPorID dura microsegundos o menos, y a
  // esa escala el reloj del sistema (y el ruido del SO) domina la medicion.
  // Por eso se repite la busqueda REPS veces y se mide el tiempo TOTAL; el
  // ruido relativo baja porque se promedia sobre muchas repeticiones.
  const int REPS = 3000;
  volatile long acumulador = 0; // evita que el compilador optimice el bucle
  long start_busqueda =
    std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now().time_since_epoch()
    ).count();

  territory* encontrado = nullptr;
  for (int rep = 0; rep < REPS; ++rep)
  {
    encontrado = buscarTerritorioPorID(id_buscado, territorios);
    acumulador += encontrado->id;
  } // rof

  long end_busqueda =
    std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now().time_since_epoch()
    ).count();
  long tiempo_busqueda = (end_busqueda - start_busqueda) / REPS; // promedio por busqueda

  // ---------------------------------------------------------------
  // Preparar dos territorios "ejercito" para la batalla, con unidades
  // de sobra para que ninguno llegue a 0 en las num_rondas rondas.
  // ---------------------------------------------------------------
  territory t_origen;
  t_origen.id = 1; t_origen.nombre = "Origen"; t_origen.color = "rojo";
  t_origen.numero_unidades = (num_rondas * 2) + 10;

  territory t_destino;
  t_destino.id = 2; t_destino.nombre = "Destino"; t_destino.color = "azul";
  t_destino.numero_unidades = (num_rondas * 2) + 10;

  std::srand(1); // semilla fija: mismas tiradas de dados en cada corrida (reproducible)

  // --- Medicion 2: num_rondas rondas de batalla (dados + comparacion) ---
  long start_batalla =
    std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now().time_since_epoch()
    ).count();

  for (int r = 0; r < num_rondas; ++r)
  {
    jugarRondaBatalla(&t_origen, &t_destino, false); // false = no imprimir en pantalla
  } // rof

  long end_batalla =
    std::chrono::duration_cast<std::chrono::nanoseconds>(
      std::chrono::steady_clock::now().time_since_epoch()
    ).count();
  long tiempo_batalla = end_batalla - start_batalla;

  // Imprimir resultado en formato CSV:
  // num_territorios;num_rondas;caso_busqueda;encontrado;tiempo_busqueda_ns;tiempo_batalla_ns
  std::cout
    << num_territorios << ";"
    << num_rondas << ";"
    << caso_busqueda << ";"
    << (encontrado != nullptr) << ";"
    << tiempo_busqueda << ";"
    << tiempo_batalla << std::endl;

  return (0);
}

// eof - test_atacar.cxx
