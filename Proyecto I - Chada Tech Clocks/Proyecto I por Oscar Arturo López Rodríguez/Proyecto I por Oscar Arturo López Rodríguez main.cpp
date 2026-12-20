/*
 * Archivo:     Proyecto I por Oscar Arturo López Rodríguez main.cpp
 * Proyecto:    Chada Tech Clocks - Proyecto I (CS 210)
 * Autor:       Oscar Arturo Lopez Rodriguez
 * Fecha:       15 de noviembre de 2026
 * Descripcion: Punto de entrada principal de la aplicacion. Mantiene una
 *              estructura minimalista delegando la inicializacion y el ciclo
 *              de control a funciones modulares definidas en Clock.h / Clock.cpp.
 */

#include "Clock.h"

int main() {
    // Instancia del objeto reloj que gestiona la hora en formato dual
    Clock chadaClock;

    // Paso 1: Solicitar al usuario la hora inicial (Get User Input for Initial Time)
    initializeClockFromUser(chadaClock);

    // Paso 2: Ejecutar el ciclo de menu, actualizacion y visualizacion simultanea
    processMenuLoop(chadaClock);

    return 0;
}