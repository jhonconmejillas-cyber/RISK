#include <iostream>
#include <fstream>
#include "game_manager.h"
#include "validacionesf.hpp"

GameManager::GameManager() {
    juego_iniciado = false; // Constructor por defecto
}

bool GameManager::readStartFile(std::string fileName){
    std::cout<<"entro a readStartFile"<<std::endl;
    if(juego_iniciado) {
        std::cout << "El juego ya ha sido iniciado. No se puede leer el archivo de inicio nuevamente." << std::endl;
        return false;
    }
    inicializarTablero();
    std::string buffer[140];
    std::string linea;   

    std::ifstream file(fileName);

    if(file.is_open()){
        std::cout<<"se logro abrir el archivo"<<std::endl;
        file.seekg(0, std::ios::end);// lleva el cursor al final del archivo
        long size = file.tellg(); // obtiene la posición actual del cursor (que es el tamaño del archivo)
        if(size == 0){// si el tamaño es cero significa que el archivo esta vacio
            std::cout<<"el archivo esta vacio"<<std::endl;
            return false;
        }
        file.seekg(0, std::ios::beg); // lleva el cursor al inicio del archivo
        int i = 0;
        std::string token;
        while(file >> token){
                buffer[i]= token;
            i++;
        }
        file.close();
    }else{
        return false;
    }
    deserializacion(buffer);
   std::cout<<"cantidad de jugadores:"<<buffer[0]<<std::endl;
   juego_iniciado = true;
   if (!jugadores.empty()) {
       turno.iniciarTurno(jugadores[0].nombre); // El primer jugador leído inicia la partida
   }
   return true;

}


void GameManager::deserializacion(std::string * buffer){
    int amountP =stoi(buffer[0]);
    std::cout<<" 0 stoi"<<std::endl;
        int amountInfranty = 0;
        switch(amountP){
            case 3:
                amountInfranty=35;
            break;
            case 4:
                amountInfranty=30;
            break;
            case 5:
                amountInfranty=25;
            break;
            case 6:
                amountInfranty=20;
            break;
        }
            std::vector<player> p;
        for(int j = 1; j<(amountP*2);j+=2){
            player jugador; 
            jugador.nombre = buffer[j];
            jugador.color = buffer[j+1];
            jugador.numero_unidades_total = amountInfranty; 
            p.push_back(jugador);
            std::cout<<"jugadores agregados"<<std::endl;
        }
            setJugadores(p);



    
        int firstTerritory=(amountP*2) +1 ;
         int lastTerritorio = (firstTerritory+ (42*3));
        for(int s = firstTerritory; s<lastTerritorio;s+=3){
            int id = stoi(buffer[s]);
            std::string color = buffer[s+1];
            int unidades = stoi(buffer[s+2]);

            territorios[id-1].color = color;
            territorios[id-1].numero_unidades = unidades;
        }  
}

Turno& GameManager::geturno(){
    return turno;
}

void GameManager::setTerritorios(std::vector<territory> t){
    territorios = t;

}


void GameManager::setJugadores(std::vector<player> p){
    jugadores = p;
}

bool GameManager::getJuegoIniciado() {
    return juego_iniciado;
}

std::vector<player> GameManager::getJugadores() {
    return jugadores;
}

std::vector<territory> GameManager::getTerritorios() {
    return territorios;
}

void GameManager::inicializarTablero(){
    territory t1;
    t1.id = 1; t1.nombre = "Alaska"; t1.continente = 0; t1.vecinos = {2, 6, 32}; t1.color = ""; t1.numero_unidades = 0;
    territorios.push_back(t1);

    territory t2;
    t2.id = 2; t2.nombre = "Alberta"; t2.continente = 0; t2.vecinos = {1, 3, 6, 7, 9}; t2.color = ""; t2.numero_unidades = 0;
    territorios.push_back(t2);

    territory t3;
    t3.id = 3; t3.nombre = "América Central"; t3.continente = 0; t3.vecinos = {2, 9, 13, 4}; t3.color = ""; t3.numero_unidades = 0;
    territorios.push_back(t3);

    territory t4;
    t4.id = 4; t4.nombre = "Estados Unidos Orientales"; t4.continente = 0; t4.vecinos = {3, 7, 8, 9}; t4.color = ""; t4.numero_unidades = 0;
    territorios.push_back(t4);

    territory t5;
    t5.id = 5; t5.nombre = "Groenlandia"; t5.continente = 0; t5.vecinos = {1, 7, 8, 15}; t5.color = ""; t5.numero_unidades = 0;
    territorios.push_back(t5);

    territory t6;
    t6.id = 6; t6.nombre = "Territorio Noroccidental"; t6.continente = 0; t6.vecinos = {1, 2, 7}; t6.color = ""; t6.numero_unidades = 0;
    territorios.push_back(t6);

    territory t7;
    t7.id = 7; t7.nombre = "Ontario"; t7.continente = 0; t7.vecinos = {2, 4, 5, 6, 8, 9}; t7.color = ""; t7.numero_unidades = 0;
    territorios.push_back(t7);

    territory t8;
    t8.id = 8; t8.nombre = "Quebec"; t8.continente = 0; t8.vecinos = {4, 5, 7, 15}; t8.color = ""; t8.numero_unidades = 0;
    territorios.push_back(t8);

    territory t9;
    t9.id = 9; t9.nombre = "Estados Unidos Occidentales"; t9.continente = 0; t9.vecinos = {2, 3, 4, 7}; t9.color = ""; t9.numero_unidades = 0;
    territorios.push_back(t9);

    territory t10;
    t10.id = 10; t10.nombre = "Argentina"; t10.continente = 1; t10.vecinos = {11, 12}; t10.color = ""; t10.numero_unidades = 0;
    territorios.push_back(t10);

    territory t11;
    t11.id = 11; t11.nombre = "Brasil"; t11.continente = 1; t11.vecinos = {10, 12, 13, 25}; t11.color = ""; t11.numero_unidades = 0;
    territorios.push_back(t11);

    territory t12;
    t12.id = 12; t12.nombre = "Perú"; t12.continente = 1; t12.vecinos = {10, 11, 13}; t12.color = ""; t12.numero_unidades = 0;
    territorios.push_back(t12);

    territory t13;
    t13.id = 13; t13.nombre = "Venezuela"; t13.continente = 1; t13.vecinos = {3, 11, 12}; t13.color = ""; t13.numero_unidades = 0;
    territorios.push_back(t13);

    territory t14;
    t14.id = 14; t14.nombre = "Gran Bretaña"; t14.continente = 2; t14.vecinos = {15, 16, 19, 20}; t14.color = ""; t14.numero_unidades = 0;
    territorios.push_back(t14);

    territory t15;
    t15.id = 15; t15.nombre = "Islandia"; t15.continente = 2; t15.vecinos = {5, 14, 16}; t15.color = ""; t15.numero_unidades = 0;
    territorios.push_back(t15);

    territory t16;
    t16.id = 16; t16.nombre = "Europa del Norte"; t16.continente = 2; t16.vecinos = {14, 15, 17, 19, 20}; t16.color = ""; t16.numero_unidades = 0;
    territorios.push_back(t16);

    territory t17;
    t17.id = 17; t17.nombre = "Escandinavia"; t17.continente = 2; t17.vecinos = {16, 19, 20}; t17.color = ""; t17.numero_unidades = 0;
    territorios.push_back(t17);

    territory t18;
    t18.id = 18; t18.nombre = "Europa del Sur"; t18.continente = 2; t18.vecinos = {19, 20, 23, 33}; t18.color = ""; t18.numero_unidades = 0;
    territorios.push_back(t18);

    territory t19;
    t19.id = 19; t19.nombre = "Ucrania"; t19.continente = 2; t19.vecinos = {14, 16, 17, 18, 20, 33}; t19.color = ""; t19.numero_unidades = 0;
    territorios.push_back(t19);

    territory t20;
    t20.id = 20; t20.nombre = "Europa Occidental"; t20.continente = 2; t20.vecinos = {14, 18, 19, 25}; t20.color = ""; t20.numero_unidades = 0;
    territorios.push_back(t20);

    territory t21;
    t21.id = 21; t21.nombre = "Congo"; t21.continente = 3; t21.vecinos = {22, 23, 25, 26}; t21.color = ""; t21.numero_unidades = 0;
    territorios.push_back(t21);

    territory t22;
    t22.id = 22; t22.nombre = "África Oriental"; t22.continente = 3; t22.vecinos = {21, 23, 24, 25, 33}; t22.color = ""; t22.numero_unidades = 0;
    territorios.push_back(t22);

    territory t23;
    t23.id = 23; t23.nombre = "Egipto"; t23.continente = 3; t23.vecinos = {20, 21, 22, 25, 33}; t23.color = ""; t23.numero_unidades = 0;
    territorios.push_back(t23);

    territory t24;
    t24.id = 24; t24.nombre = "Madagascar"; t24.continente = 3; t24.vecinos = {22, 25, 26}; t24.color = ""; t24.numero_unidades = 0;
    territorios.push_back(t24);

    territory t25;
    t25.id = 25; t25.nombre = "África del Norte"; t25.continente = 3; t25.vecinos = {11, 20, 21, 23, 33}; t25.color = ""; t25.numero_unidades = 0;
    territorios.push_back(t25);

    territory t26;
    t26.id = 26; t26.nombre = "África del Sur"; t26.continente = 3; t26.vecinos = {21, 22, 24}; t26.color = ""; t26.numero_unidades = 0;
    territorios.push_back(t26);

    territory t27;
    t27.id = 27; t27.nombre = "Afganistán"; t27.continente = 4; t27.vecinos = {28, 30, 33, 36, 37}; t27.color = ""; t27.numero_unidades = 0;
    territorios.push_back(t27);

    territory t28;
    t28.id = 28; t28.nombre = "China"; t28.continente = 4; t28.vecinos = {27, 29, 30, 34, 35, 37}; t28.color = ""; t28.numero_unidades = 0;
    territorios.push_back(t28);

    territory t29;
    t29.id = 29; t29.nombre = "India"; t29.continente = 4; t29.vecinos = {27, 28, 33, 35}; t29.color = ""; t29.numero_unidades = 0;
    territorios.push_back(t29);

    territory t30;
    t30.id = 30; t30.nombre = "Irkutsk"; t30.continente = 4; t30.vecinos = {27, 28, 34, 36, 38}; t30.color = ""; t30.numero_unidades = 0;
    territorios.push_back(t30);

    territory t31;
    t31.id = 31; t31.nombre = "Japón"; t31.continente = 4; t31.vecinos = {32, 34, 35}; t31.color = ""; t31.numero_unidades = 0;
    territorios.push_back(t31);

    territory t32;
    t32.id = 32; t32.nombre = "Kamchatka"; t32.continente = 4; t32.vecinos = {1, 30, 31, 34, 38}; t32.color = ""; t32.numero_unidades = 0;
    territorios.push_back(t32);

    territory t33;
    t33.id = 33; t33.nombre = "Medio Oriente"; t33.continente = 4; t33.vecinos = {18, 19, 22, 23, 25, 27, 29}; t33.color = ""; t33.numero_unidades = 0;
    territorios.push_back(t33);

    territory t34;
    t34.id = 34; t34.nombre = "Mongolia"; t34.continente = 4; t34.vecinos = {28, 30, 31, 32, 36, 38}; t34.color = ""; t34.numero_unidades = 0;
    territorios.push_back(t34);

    territory t35;
    t35.id = 35; t35.nombre = "Siam"; t35.continente = 4; t35.vecinos = {28, 29, 31, 40}; t35.color = ""; t35.numero_unidades = 0;
    territorios.push_back(t35);

    territory t36;
    t36.id = 36; t36.nombre = "Siberia"; t36.continente = 4; t36.vecinos = {27, 28, 30, 34, 37, 38}; t36.color = ""; t36.numero_unidades = 0;
    territorios.push_back(t36);

    territory t37;
    t37.id = 37; t37.nombre = "Ural"; t37.continente = 4; t37.vecinos = {27, 28, 36}; t37.color = ""; t37.numero_unidades = 0;
    territorios.push_back(t37);

    territory t38;
    t38.id = 38; t38.nombre = "Yakutsk"; t38.continente = 4; t38.vecinos = {30, 32, 34, 36}; t38.color = ""; t38.numero_unidades = 0;
    territorios.push_back(t38);

    territory t39;
    t39.id = 39; t39.nombre = "Australia Oriental"; t39.continente = 5; t39.vecinos = {40, 41, 42}; t39.color = ""; t39.numero_unidades = 0;
    territorios.push_back(t39);

    territory t40;
    t40.id = 40; t40.nombre = "Indonesia"; t40.continente = 5; t40.vecinos = {35, 39, 41}; t40.color = ""; t40.numero_unidades = 0;
    territorios.push_back(t40);

    territory t41;
    t41.id = 41; t41.nombre = "Nueva Guinea"; t41.continente = 5; t41.vecinos = {39, 40, 42}; t41.color = ""; t41.numero_unidades = 0;
    territorios.push_back(t41);

    territory t42;
    t42.id = 42; t42.nombre = "Australia Occidental"; t42.continente = 5; t42.vecinos = {39, 41}; t42.color = ""; t42.numero_unidades = 0;
    territorios.push_back(t42);
}