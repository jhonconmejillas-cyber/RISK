#ifndef VALIDACIONESF_HPP
#define VALIDACIONESF_HPP   
#include <string>

bool esTodoNumerosValido(std::string str){
    for(char c : str){
        if(c>=48 && c<=57){
            return false;
        }
    }
    return true;
}

bool nombreValido(std::string nombre){
    if(nombre.size() < 9){
        return true;
        for(char c : nombre){
            if(c ==' '){
                return true;
            }
        }
    }
    return false;
}

bool esArchivotxtValido(std::string archivo){
    // Verificar si el archivo tiene la extensión ".txt"
    std::string extraccion = archivo.substr(archivo.size() - 4);
    if (archivo.size() >= 4 && extraccion == ".txt") {
        return true;
    } else {
        return false;
    }

}

bool esArchivoBinValido(std::string archivo){
    // Verificar si el archivo tiene la extensión ".bin"
    std::string extraccion = archivo.substr(archivo.size() - 4);
    if (archivo.size() >= 4 && extraccion == ".bin") {
        return true;
    } else {
        return false;
    }

}


/*

bool esTerritorioValido(){

}
*/

#endif