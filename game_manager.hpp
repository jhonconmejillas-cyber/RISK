#include "structs.h"

GameManager::GameManager() {
    juego_iniciado = false; // Constructor por defecto
}

void GameManager::readStartFile(std::string fileName){
    std::cout<<"entro a readStartFile"<<std::endl;
    if(juego_iniciado) {
        std::cout << "El juego ya ha sido iniciado. No se puede leer el archivo de inicio nuevamente." << std::endl;
        return;
    }
    std::string buffer[50];
    std::string linea;   

    std::ifstream file(fileName);

    if(file.is_open()){
        int i = 0;
        while(getline(file, linea)){
                buffer[i]= linea;
            i++;
        }
        file.close();
    }
    else{
        std::cout<< " no se puede abrir el archivo"<<std::endl;
    }
   std::cout<<"cantidad de jugadores:"<<buffer[0]<<std::endl;
   juego_iniciado = true;
}