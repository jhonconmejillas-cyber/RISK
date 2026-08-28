#include "jugador.h"
#include "territorio.h"
#include "turno.h"
#include "game_manager.hpp"
#include "validacionesf.hpp"
#include "turno.hpp"
#include "atacar.hpp"

int main() {
    std::string entrada;
    bool ejecutando = true;
    GameManager juego; // Crear una instancia de GameManager

    std::cout << "Sistema de ayuda para jugar RISK" << std::endl;
    std::cout << "Escribe 'ayuda' para ver los comandos disponibles" << std::endl; // Mensajes iniciales

    while (ejecutando == true) { // Bucle prinicipal (Corregido '=' por '==')
        std::cout << "$ "; // Leer lo que ingresa el usuario
        std::getline(std::cin, entrada);

        std::stringstream ss(entrada); // El stringstream agarra lo escrito por el usuario y lo divide por palabras (recomendación de usar stringstream dada por IA generativa (Gemini))
        std::string palabra;
        std::vector<std::string> instruccion; // Vector dónde se van a guardar las palabras dadas por el usuario

        while (ss >> palabra) {  // Con este while se va extrayendo cada palabra separada por espacios y se guarda en el vector instruccion
            instruccion.push_back(palabra);
        }

        if (instruccion.empty()) {  // Si el usuario no dió ningún comando se vuelve a pedir
            continue;
        }

        std::string comando = instruccion[0];

        if (comando == "ayuda") { // Ahora se pasa a validar que los comandos dados si sean correctos
            if (instruccion.size() == 1) { // Que valide si es de tamaño 1 es para ver si escribió solamente ayuda o ayuda con algún comando específico
                std::cout << "Comandos disponibles:" << std::endl; // Ayuda general para mostrar todos los comandos
                std::cout << "inicializar, obtener_unidades, atacar, fortificar, estado_juego, guardar, guardar_comprimido, costo_conquista, conquista_mas_barata, salir" << std::endl;
            } else if (instruccion.size() == 2) {
                std::string comando_ayuda = instruccion[1];
                if (comando_ayuda == "inicializar") {
                    std::cout << "Uso: inicializar <archivo_inicio.txt>" << std::endl;
                    std::cout << "Inicializa el juego con los datos contenidos en el archivo de texto" << std::endl;
                }
                else if (comando_ayuda == "obtener_unidades") {
                    std::cout << "Uso: obtener_unidades <nombre_jugador>" << std::endl;
                    std::cout << "Inicia el proceso para que el jugador reclame y ubique nuevas unidades para su ejercito" << std::endl;
                }
                else if (comando_ayuda == "atacar") {
                    std::cout << "Uso: atacar <nombre_jugador>" << std::endl;
                    std::cout << "Inicia el proceso de ataque para el jugador en su turno contra otro jugador" << std::endl;
                }
                else if (comando_ayuda == "fortificar") {
                    std::cout << "Uso: fortificar <nombre_jugador>" << std::endl;
                    std::cout << "Inicia la fase de fortificacion, lo cual le permite al jugador mover unidades entre territorios vecinos propios" << std::endl;
                }
                else if (comando_ayuda == "estado_juego") {
                    std::cout << "Uso: estado_juego" << std::endl;
                    std::cout << "Muestra un resumen de la partida en curso (jugadores, territorios y unidades)" << std::endl;
                }
                else if (comando_ayuda == "guardar") {
                    std::cout << "Uso: guardar <nombre_archivo>" << std::endl;
                    std::cout << "Guarda el estado actual de la partida en un archivo de texto plano" << std::endl;
                }
                else if (comando_ayuda == "guardar_comprimido") {
                    std::cout << "Uso: guardar_comprimido <nombre_archivo.bin>" << std::endl;
                    std::cout << "Guarda el estado actual de la partida comprimido usando la codificacion de Huffman" << std::endl;
                }
                else if (comando_ayuda == "costo_conquista") {
                    std::cout << "Uso: costo_conquista <nombre_jugador> <territorio>" << std::endl;
                    std::cout << "Calcula el costo y la ruta de territorios a conquistar para llegar al territorio especificado" << std::endl;
                }
                else if (comando_ayuda == "conquista_mas_barata") {
                    std::cout << "Uso: conquista_mas_barata <nombre_jugador>" << std::endl;
                    std::cout << "Analiza y muestra el territorio cuya conquista implicaria el menor costo en ejercitos" << std::endl;
                }
                else if (comando_ayuda == "salir") {
                    std::cout << "Uso: salir" << std::endl;
                    std::cout << "Cierra el juego y termina la ejecucion" << std::endl;
                }
                else {
                    std::cout << "No hay ayuda disponible. El comando '" << comando_ayuda << "' no existe en el sistema" << std::endl; // Caso "estandar" en el que el comando con el que se pide ayuda no existe
                }
            } else {
                std::cout << "Formato incorrecto. Uso: ayuda [comando]" << std::endl; // Caso en el que está mal escrito el comando de ayuda
            }
        }

        else if (comando == "salir") {
            if (instruccion.size() == 1) {
                exit(0); // Cierra el juego y termina la ejecucion
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: salir" << std::endl;
            }
        }

        else if (comando == "inicializar") {
            // AQUÍ IRA TODO LO DE LA ENTREGA 1
            if (instruccion.size() == 2) { // Cambiado 'tokens' por 'instruccion'
                std::string archivo = instruccion[1]; // Cambiado 'tokens' por 'instruccion'
                std::cout << "Validando inicializacion con el archivo: " << archivo << "..." << std::endl;
                if(!esArchivotxtValido(archivo)){
                    std::cout<<"El archivo no es valido, debe ser un archivo de texto plano con extension .txt"<<std::endl;
                    continue;
                }
                else{
                    bool read = juego.readStartFile(archivo); // Llamada a la función readStartFile con el nombre del archivo proporcionado por el usuario
                    if(read){
                        std::cout << "El juego ha sido inicializado correctamente con el archivo: " << archivo << std::endl;
                    } else {
                        std::cout << "No se pudo inicializar el juego con el archivo: " << archivo << std::endl;
                    }
                }
                
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: inicializar <archivo_inicio.txt>" << std::endl;
            }
        }

        else if (comando == "obtener_unidades") {
            // AQUÍ IRA TODO LO DE LA ENTREGA 1
            if(!juego.getJuegoIniciado()) {
                std::cout << "El juego no ha sido inicializado. Por favor, inicializa el juego antes de obtener unidades." << std::endl;
                continue;
            }
            
            if (instruccion.size() == 2) {
                if(!nombreValido(instruccion[1])){
                std::cout<<"El nombre del jugador no es valido, debe ser menor a 9 caracteres y no contener espacios"<<std::endl;
                continue;
                }
                std::string nombre_jugador = instruccion[1];
                if (!juego.geturno().validarFaseUnidades(nombre_jugador)) {
                    std::cout << "(Jugador fuera de turno) No es el turno del jugador " << nombre_jugador << "." << std::endl;
                    continue;
                }
                std::cout << "Procesando obtencion de unidades para el jugador: " << nombre_jugador << "..." << std::endl;
                // TODO entrega 1: calculo real de unidades por territorios/continentes/cartas
                juego.geturno().marcarUnidadesReclamadas();
                std::cout << "(Comando correcto) El jugador " << nombre_jugador << " ha terminado de reclamar y ubicar sus unidades." << std::endl;
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: obtener_unidades <nombre_jugador>" << std::endl;
            }
        }

        else if (comando == "atacar") {
            if(!juego.getJuegoIniciado()) {
                std::cout << "(Juego no inicializado) Esta partida no ha sido inicializada correctamente." << std::endl;
                continue;
            }
            if (instruccion.size() == 2) {
                if(!nombreValido(instruccion[1])){
                    std::cout<<"El nombre del jugador no es valido, debe ser menor a 9 caracteres y no contener espacios"<<std::endl;
                    continue;
                }
                std::string nombre_jugador = instruccion[1];
                comandoAtacar(nombre_jugador, juego);
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: atacar <nombre_jugador>" << std::endl;
            }
        }

        else if (comando == "fortificar") {
            if(!juego.getJuegoIniciado()) {
                std::cout << "El juego no ha sido inicializado. Por favor, inicializa el juego antes de obtener unidades." << std::endl;
                continue;
            }
            
            if (instruccion.size() == 2) {
                if(!nombreValido(instruccion[1])){
                std::cout<<"El nombre del jugador no es valido, debe ser menor a 9 caracteres y no contener espacios"<<std::endl;
                continue;
                }
                std::string nombre_jugador = instruccion[1];
                std::cout << "Procesando fortificacion para el jugador: " << nombre_jugador << "..." << std::endl;
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: fortificar <nombre_jugador>" << std::endl;
            }
        }

        else if (comando == "estado_juego") {
            // AQUÍ IRA TODO LO DE LA ENTREGA 1
            if(!juego.getJuegoIniciado()) {
                std::cout << "El juego no ha sido inicializado. Por favor, inicializa el juego antes de obtener unidades." << std::endl;
                continue;
            }
            if (instruccion.size() == 1) {
                std::cout << "Mostrando el estado actual del juego..." << std::endl;
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: estado_juego" << std::endl;
            }
        }

        else if (comando == "guardar") {
            // AQUÍ IRA TODO LO DE LA ENTREGA 2
            if(!juego.getJuegoIniciado()) {
                std::cout << "El juego no ha sido inicializado. Por favor, inicializa el juego antes de obtener unidades." << std::endl;
                continue;
            }
            if (instruccion.size() == 2) {
                std::string archivo = instruccion[1];
                std::cout << "Guardando la partida en el archivo: " << archivo << "..." << std::endl;
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: guardar <nombre_archivo>" << std::endl;
            }
        }

        else if (comando == "guardar_comprimido") {
            // AQUÍ IRA TODO LO DE LA ENTREGA 2
            if(!juego.getJuegoIniciado()) {
                std::cout << "El juego no ha sido inicializado. Por favor, inicializa el juego antes de obtener unidades." << std::endl;
                continue;
            }
            
            if (instruccion.size() == 2) {
                if (!esArchivoBinValido(instruccion[1])) {
                std::cout << "El archivo no es valido, debe ser un archivo binario con extension .bin" << std::endl;
                continue;
            }
                std::string archivo = instruccion[1];
                std::cout << "Guardando y comprimiendo la partida en el archivo: " << archivo << "..." << std::endl;
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: guardar_comprimido <nombre_archivo.bin>" << std::endl;
            }
        }

        else if (comando == "costo_conquista") {
            // AQUÍ IRA TODO LO DE LA ENTREGA 3
            if(!juego.getJuegoIniciado()) {
                std::cout << "El juego no ha sido inicializado. Por favor, inicializa el juego antes de obtener unidades." << std::endl;
                continue;
            }
            
            if (instruccion.size() == 3) {
                if(!nombreValido(instruccion[1])){
                std::cout<<"El nombre del jugador no es valido, debe ser menor a 9 caracteres y no contener espacios"<<std::endl;
                continue;
                }
                std::string nombre_jugador = instruccion[1];
                if(!esTodoNumerosValido(instruccion[2])){
                std::cout<<"El territorio no es valido, debe ser un numero"<<std::endl;
                continue;
                }
                int territorio = std::stoi(instruccion[2]);
                std::cout << "Calculando costo de conquista del territorio " << territorio << " para el jugador " << nombre_jugador << "..." << std::endl;
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: costo_conquista <nombre_jugador> <territorio>" << std::endl;
            }
        }

        else if (comando == "conquista_mas_barata") {
            // AQUÍ IRA TODO LO DE LA ENTREGA 3
            if(!juego.getJuegoIniciado()) {
                std::cout << "El juego no ha sido inicializado. Por favor, inicializa el juego antes de obtener unidades." << std::endl;
                continue;
            }
            
            if (instruccion.size() == 2) {
                if(!nombreValido(instruccion[1])){
                std::cout<<"El nombre del jugador no es valido, debe ser menor a 9 caracteres y no contener espacios"<<std::endl;
                continue;
                }
                std::string nombre_jugador = instruccion[1];
                std::cout << "Calculando la conquista mas barata para el jugador: " << nombre_jugador << "..." << std::endl;
            } else {
                std::cout << "Comando incompleto o incorrecto. Uso: conquista_mas_barata <nombre_jugador>" << std::endl;
            }
        }

        else { // Caso en el que no se reconoce el comando ingresado
            std::cout << "Comando no reconocido. Escribe 'ayuda' para ver la lista de comandos." << std::endl;
        }
    }

    return 0;
}
