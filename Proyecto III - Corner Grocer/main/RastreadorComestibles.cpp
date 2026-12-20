/**
 * Proyecto: 7-3 Proyecto III - Rastreador de Articulos Corner Grocer (Chada Tech)
 * Archivo: RastreadorComestibles.cpp
 * Autor: Oscar Arturo Lopez Rodriguez
 * Descripcion: Implementacion de la clase RastreadorComestibles para procesar
 *              registros cronologicos de ventas, respaldar frecuencias en
 *              frequency.dat y desplegar consultas e histogramas.
 */

#include "RastreadorComestibles.h"
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

 // Constructor que inicializa las rutas de los archivos de entrada y respaldo
RastreadorComestibles::RastreadorComestibles(
    const std::string& archivoEntrada,
    const std::string& archivoRespaldo)
    : rutaArchivoEntrada(archivoEntrada), rutaArchivoRespaldo(archivoRespaldo) {
}

// Elimina espacios en blanco, tabulaciones y saltos de linea (\r, \n) al inicio y final
std::string RastreadorComestibles::recortarEspacios(const std::string& texto) {
    const std::string caracteresEspacio = " \t\r\n\v\f";
    const size_t inicio = texto.find_first_not_of(caracteresEspacio);
    if (inicio == std::string::npos) {
        return "";
    }
    const size_t fin = texto.find_last_not_of(caracteresEspacio);
    return texto.substr(inicio, fin - inicio + 1);
}

// Normaliza una palabra a formato Capitalizado (ej. "spinach" o "SPINACH" -> "Spinach")
std::string RastreadorComestibles::normalizarNombreArticulo(const std::string& palabra) {
    std::string limpia = recortarEspacios(palabra);
    if (limpia.empty()) {
        return "";
    }

    limpia[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(limpia[0])));
    for (size_t i = 1; i < limpia.size(); ++i) {
        limpia[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(limpia[i])));
    }
    return limpia;
}

// Verifica que la entrada contenga al menos una letra y no posea caracteres de control invalidos
bool RastreadorComestibles::esNombreArticuloValido(const std::string& texto) const {
    const std::string limpio = recortarEspacios(texto);
    if (limpio.empty()) {
        return false;
    }

    bool contieneLetra = false;
    for (unsigned char c : limpio) {
        if (std::isalpha(c)) {
            contieneLetra = true;
        }
        else if (!std::isspace(c) && c != '-') {
            return false; // Rechaza numeros puros o simbolos extranos
        }
    }
    return contieneLetra;
}

// Lee el archivo CS210_Project_Three_Input_File.txt y acumula cada compra en std::map
void RastreadorComestibles::cargarDatosDesdeArchivo() {
    std::ifstream archivoEntrada(rutaArchivoEntrada);
    if (!archivoEntrada.is_open()) {
        throw std::runtime_error(
            "No se pudo abrir el archivo de entrada '" + rutaArchivoEntrada +
            "'. Verifique que se encuentre en el directorio del proyecto."
        );
    }

    frecuenciasArticulos.clear();
    std::string linea;

    while (std::getline(archivoEntrada, linea)) {
        std::string articuloNormalizado = normalizarNombreArticulo(linea);
        if (!articuloNormalizado.empty()) {
            // El operador [] de std::map inserta con valor 0 si no existe e incrementa en 1
            ++frecuenciasArticulos[articuloNormalizado];
        }
    }

    archivoEntrada.close();

    if (frecuenciasArticulos.empty()) {
        throw std::runtime_error(
            "El archivo '" + rutaArchivoEntrada + "' esta vacio o no contiene registros validos."
        );
    }
}

// Crea frequency.dat automaticamente al iniciar el programa como respaldo de datos
void RastreadorComestibles::generarArchivoRespaldo() const {
    std::ofstream archivoSalida(rutaArchivoRespaldo);
    if (!archivoSalida.is_open()) {
        throw std::runtime_error(
            "No se pudo crear el archivo de respaldo '" + rutaArchivoRespaldo + "'."
        );
    }

    for (const auto& par : frecuenciasArticulos) {
        archivoSalida << par.first << " " << par.second << "\n";
    }

    if (!archivoSalida.good()) {
        throw std::runtime_error(
            "Ocurrio un error de escritura al guardar '" + rutaArchivoRespaldo + "'."
        );
    }

    archivoSalida.close();
}

// Opcion 1: Busca un articulo y devuelve su frecuencia (0 si no se compro en el dia)
int RastreadorComestibles::obtenerFrecuenciaArticulo(const std::string& articuloBuscado) const {
    const std::string claveNormalizada = normalizarNombreArticulo(articuloBuscado);
    const auto iterador = frecuenciasArticulos.find(claveNormalizada);

    if (iterador != frecuenciasArticulos.end()) {
        return iterador->second;
    }
    return 0;
}

// Opcion 2: Muestra cada articulo emparejado con su cantidad numerica de compras
void RastreadorComestibles::imprimirListaFrecuencias() const {
    std::cout << "\n--- LISTA DE FRECUENCIA DE ARTICULOS COMPRADOS ---\n";
    for (const auto& par : frecuenciasArticulos) {
        std::cout << par.first << " " << par.second << "\n";
    }
}

// Opcion 3: Muestra el histograma con tantos asteriscos (*) como la frecuencia del articulo
void RastreadorComestibles::imprimirHistograma() const {
    std::cout << "\n--- HISTOGRAMA DE FRECUENCIA DE ARTICULOS ---\n";
    for (const auto& par : frecuenciasArticulos) {
        std::cout << par.first << std::string(static_cast<size_t>(par.second), '*') << "\n";
    }
}

int RastreadorComestibles::obtenerTotalArticulosUnicos() const {
    return static_cast<int>(frecuenciasArticulos.size());
}