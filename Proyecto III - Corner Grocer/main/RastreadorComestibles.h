/**
 * Proyecto: 7-3 Proyecto III - Rastreador de Articulos Corner Grocer (Chada Tech)
 * Archivo: RastreadorComestibles.h
 * Autor: Oscar Arturo Lopez Rodriguez
 * Curso: CS 210ES - Lenguajes de Programacion (Southern New Hampshire University)
 * Referencia: Joyanes Aguilar, L. (2006). Programacion en C++: algoritmos, estructuras
 *             de datos y objetos (2.a ed.). McGraw-Hill Espana. (Caps. 9, 13, 16 y 22).
 */

#ifndef RASTREADOR_COMESTIBLES_H
#define RASTREADOR_COMESTIBLES_H

#include <map>
#include <string>

class RastreadorComestibles {
private:
    std::string rutaArchivoEntrada;                 // Ruta del registro diario de compras
    std::string rutaArchivoRespaldo;                // Ruta del archivo de respaldo (frequency.dat)
    std::map<std::string, int> frecuenciasArticulos; // Mapa ordenado: Articulo -> Frecuencia

    // Metodos auxiliares privados para limpieza y normalizacion de cadenas
    static std::string recortarEspacios(const std::string& texto);
    static std::string normalizarNombreArticulo(const std::string& palabra);

public:
    // Constructor parametrizado con valores por defecto institucionales
    explicit RastreadorComestibles(
        const std::string& archivoEntrada = "CS210_Project_Three_Input_File.txt",
        const std::string& archivoRespaldo = "frequency.dat"
    );

    // Carga y contabiliza los articulos desde el archivo de entrada (lanza runtime_error si falla)
    void cargarDatosDesdeArchivo();

    // Crea automaticamente frequency.dat al inicio del programa sin intervencion del usuario
    void generarArchivoRespaldo() const;

    // Opcion 1: Retorna la frecuencia numerica de un articulo especifico (insensible a mayusculas)
    int obtenerFrecuenciaArticulo(const std::string& articuloBuscado) const;

    // Opcion 2: Imprime todos los articulos junto con su frecuencia numerica
    void imprimirListaFrecuencias() const;

    // Opcion 3: Imprime el histograma de frecuencias usando asteriscos (*)
    void imprimirHistograma() const;

    // Metodos de consulta sobre el estado del inventario
    bool esNombreArticuloValido(const std::string& texto) const;
    int obtenerTotalArticulosUnicos() const;
};

#endif // RASTREADOR_COMESTIBLES_H #pragma once
