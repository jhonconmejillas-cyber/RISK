#include "structs.h"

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
        int i = 0;
        while(getline(file, linea,',')){
                buffer[i]= linea;
            i++;
        }
        file.close();
        std::cout<<"se logro lectura de lineas"<<std::endl;
    }else{
        std::cout<< " no se puede abrir el archivo"<<std::endl;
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
        std::cout<<"se logro cantidad de jugadores e infanteria"<<std::endl;
            int firstTerritory;
        for(int j = 1; j<(amountP*2);j+=2){
            player jugador; 
            std::vector<player> p;

            jugador.nombre = buffer[j];
            std::cout<<"primer stoi"<<std::endl;
            jugador.color = buffer[j+1];
            jugador.numero_unidades_total = amountInfranty; 
            p.push_back(jugador);
                setJugadores(p);

            firstTerritory = j;
            std::cout<<"jugadores agregados"<<std::endl;
        }

         int lastTerritorio = (firstTerritory+ (42*3));
        for(int s = firstTerritory + 1; s<= lastTerritorio;s+=3){
            territory territorio;
            std::vector<territory> t;
        std::cout<<"se crea vector t"<<std::endl;
            territorio.id = stoi(buffer[s]);
            std::cout<<"2 stoi"<<std::endl;
            territorio.color = buffer[s+1];
            territorio.numero_unidades = stoi(buffer[s+2]);
            std::cout<<"3 stoi"<<std::endl;
            t.push_back(territorio);
            setTerritorios(t);
        }  
}

void GameManager::setTerritorios(std::vector<territory> t){
    territorios = t;

}


void GameManager::setJugadores(std::vector<player> p){
    jugadores = p;
}