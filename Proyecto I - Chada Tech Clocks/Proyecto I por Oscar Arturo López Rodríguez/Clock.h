/*
 * Archivo:     Clock.h
 * Proyecto:    Chada Tech Clocks - Proyecto I (CS 210)
 * Autor:       Oscar Arturo Lopez Rodriguez
 * Fecha:       15 de noviembre de 2026
 * Descripcion: Archivo de cabecera que define la clase Clock y declara los
 *              prototipos de las funciones auxiliares de interfaz de usuario
 *              y formateo de tiempo, aplicando principios de modularidad y
 *              encapsulamiento (Joyanes Aguilar, 2006).
 */

#ifndef CHADA_TECH_CLOCK_H
#define CHADA_TECH_CLOCK_H

#include <string>

 // Constantes simbolicas para evitar numeros magicos (Joyanes Aguilar, 2006, Cap. 2)
const int HOURS_IN_DAY = 24;
const int TWELVE_HOUR_CYCLE = 12;
const int MINUTES_IN_HOUR = 60;
const int SECONDS_IN_MINUTE = 60;
const int MENU_EXIT_OPTION = 4;

/**
 * Clase Clock
 * Modela el estado interno del tiempo en formato base de 24 horas y proporciona
 * metodos seguros para incrementar horas, minutos y segundos con desbordamiento
 * automatico, asi como metodos para formatear la salida en 12 y 24 horas.
 */
class Clock {
private:
    int m_hours;    // Almacena las horas en rango [0, 23]
    int m_minutes;  // Almacena los minutos en rango [0, 59]
    int m_seconds;  // Almacena los segundos en rango [0, 59]

public:
    // Constructor por defecto y parametrizado
    Clock();
    Clock(int initialHours, int initialMinutes, int initialSeconds);

    // Metodos modificadores (Setters) con validacion de limites
    void setTime(int hours, int minutes, int seconds);

    // Metodos consultores (Getters) marcados como const para seguridad de datos
    int getHours() const;
    int getMinutes() const;
    int getSeconds() const;

    // Operaciones de incremento de tiempo conforme al diagrama de flujo
    void addHour();
    void addMinute();
    void addSecond();

    // Generadores de cadenas formateadas (ISO 8601 24h y estandar 12h AM/PM)
    std::string getFormatted12HourTime() const;
    std::string getFormatted24HourTime() const;
};

// Prototipos de funciones modulares de soporte (Joyanes Aguilar, 2006, Cap. 6)
std::string twoDigitString(int number);
int getValidatedIntInput(const std::string& prompt, int minValue, int maxValue);
void initializeClockFromUser(Clock& clock);
void displayClocks(const Clock& clock);
void displayMenu();
void processMenuLoop(Clock& clock);

#endif // CHADA_TECH_CLOCK_H