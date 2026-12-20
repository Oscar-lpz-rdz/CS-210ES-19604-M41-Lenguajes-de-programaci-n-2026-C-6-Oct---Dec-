/**
 * Proyecto: 7-3 Proyecto III - Rastreador de Articulos Corner Grocer (Chada Tech)
 * Archivo: main.cpp
 * Autor: Oscar Arturo Lopez Rodriguez
 * Descripcion: Punto de entrada de la aplicacion. Ejecuta la carga automatica
 *              y el respaldo inicial en frequency.dat sin intervencion del usuario,
 *              y gestiona el menu interactivo con validacion estricta de entradas.
 */

#include "RastreadorComestibles.h"
#include <cctype>
#include <exception>
#include <iostream>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

 // Despliega el menu principal de Corner Grocer
void mostrarMenu() {
    std::cout << "\n==========================================================\n";
    std::cout << "      CORNER GROCER - SISTEMA DE SEGUIMIENTO DE ARTICULOS \n";
    std::cout << "==========================================================\n";
    std::cout << "  1. Buscar frecuencia de un articulo especifico\n";
    std::cout << "  2. Imprimir lista de frecuencias de todos los articulos\n";
    std::cout << "  3. Imprimir histograma de frecuencias de articulos\n";
    std::cout << "  4. Salir del programa\n";
    std::cout << "----------------------------------------------------------\n";
}

// Desafio Opcional: Valida que la opcion del menu sea estrictamente un entero entre 1 y 4
int leerOpcionMenuValidada() {
    std::string entrada;

    while (true) {
        std::cout << "Seleccione una opcion (1-4): ";
        if (!std::getline(std::cin, entrada)) {
            throw std::runtime_error("Se detecto el cierre inesperado del flujo de entrada.");
        }

        // Eliminar espacios en blanco laterales
        const size_t inicio = entrada.find_first_not_of(" \t\r\n");
        const size_t fin = entrada.find_last_not_of(" \t\r\n");

        if (inicio == std::string::npos) {
            std::cout << "  [Error] La entrada no puede estar vacia. Ingrese un numero del 1 al 4.\n";
            continue;
        }

        const std::string limpia = entrada.substr(inicio, fin - inicio + 1);

        // Verificar que todos los caracteres sean digitos (rechaza "1abc", "-1", "2.5", etc.)
        bool soloDigitos = true;
        for (unsigned char c : limpia) {
            if (!std::isdigit(c)) {
                soloDigitos = false;
                break;
            }
        }

        if (!soloDigitos) {
            std::cout << "  [Error] Entrada invalida ('" << limpia
                << "'). Debe ingresar un numero entero entre 1 y 4.\n";
            continue;
        }

        try {
            int opcion = std::stoi(limpia);
            if (opcion >= 1 && opcion <= 4) {
                return opcion;
            }
            std::cout << "  [Error] Opcion fuera de rango (" << opcion
                << "). Seleccione un numero entre 1 y 4.\n";
        }
        catch (const std::exception&) {
            std::cout << "  [Error] Numero fuera de limite permitido. Intente nuevamente.\n";
        }
    }
}

// Desafio Opcional: Valida la palabra ingresada por el usuario en la Opcion 1
std::string leerArticuloValidado(const RastreadorComestibles& rastreador) {
    std::string articulo;

    while (true) {
        std::cout << "\nIngrese el nombre del articulo que desea buscar (ej. Spinach, Apples): ";
        if (!std::getline(std::cin, articulo)) {
            throw std::runtime_error("Se detecto el cierre inesperado del flujo de entrada.");
        }

        if (rastreador.esNombreArticuloValido(articulo)) {
            return articulo;
        }

        std::cout << "  [Error] Entrada invalida. Ingrese un nombre de articulo alfabetico valido "
            << "(sin numeros ni simbolos especiales).\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        // Instanciacion del rastreador con los archivos oficiales de Corner Grocer
        RastreadorComestibles rastreador(
            "CS210_Project_Three_Input_File.txt",
            "frequency.dat"
        );

        // Carga inicial y creacion automatica de frequency.dat sin intervencion del usuario
        rastreador.cargarDatosDesdeArchivo();
        rastreador.generarArchivoRespaldo();

        std::cout << "[Sistema] Datos cargados correctamente ("
            << rastreador.obtenerTotalArticulosUnicos() << " articulos unicos).\n";
        std::cout << "[Respaldo] Archivo 'frequency.dat' generado automaticamente.\n";

        int opcion = 0;
        do {
            mostrarMenu();
            opcion = leerOpcionMenuValidada();

            switch (opcion) {
            case 1: {
                std::string articuloBuscado = leerArticuloValidado(rastreador);
                int frecuencia = rastreador.obtenerFrecuenciaArticulo(articuloBuscado);

                std::cout << "\nResultado de busqueda -> " << articuloBuscado
                    << ": " << frecuencia
                    << (frecuencia == 1 ? " vez comprada.\n" : " veces compradas.\n");
                if (frecuencia == 0) {
                    std::cout << "  (Nota: El articulo no figura en el registro de ventas de hoy.)\n";
                }
                break;
            }
            case 2:
                rastreador.imprimirListaFrecuencias();
                break;

            case 3:
                rastreador.imprimirHistograma();
                break;

            case 4:
                std::cout << "\nCerrando el sistema de Corner Grocer. Hasta pronto!\n";
                break;
            }
        } while (opcion != 4);

    }
    catch (const std::exception& ex) {
        std::cerr << "\n[ERROR CRITICO DEL SISTEMA]: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}