#include "structs.h"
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



        std::vector<territory> t;
        int firstTerritory=(amountP*2) +1 ;
         int lastTerritorio = (firstTerritory+ (42*3));
        for(int s = firstTerritory; s<lastTerritorio;s+=3){
            territory territorio;
            
            territorio.id = stoi(buffer[s]);
            territorio.color = buffer[s+1];
            territorio.numero_unidades = stoi(buffer[s+2]);
            t.push_back(territorio);
        }  
        setTerritorios(t);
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