/*
 * Archivo:     Clock.cpp
 * Proyecto:    Chada Tech Clocks - Proyecto I (CS 210)
 * Autor:       Oscar Arturo Lopez Rodriguez
 * Fecha:       15 de noviembre de 2026
 * Descripcion: Implementacion de los metodos de la clase Clock y de las
 *              funciones modulares encargadas de la validacion de entradas,
 *              despliegue simultaneo de relojes (12h y 24h) y control del menu.
 */

#include "Clock.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>

 // ============================================================================
 // Implementacion de metodos de la clase Clock
 // ============================================================================

 /**
  * Constructor por defecto: inicializa el reloj en 00:00:00.
  */
Clock::Clock() : m_hours(0), m_minutes(0), m_seconds(0) {}

/**
 * Constructor parametrizado: establece la hora inicial validada.
 */
Clock::Clock(int initialHours, int initialMinutes, int initialSeconds) {
    setTime(initialHours, initialMinutes, initialSeconds);
}

/**
 * Asigna valores de hora, minuto y segundo verificando rangos validos.
 */
void Clock::setTime(int hours, int minutes, int seconds) {
    if (hours >= 0 && hours < HOURS_IN_DAY) {
        m_hours = hours;
    }
    else {
        m_hours = 0;
    }

    if (minutes >= 0 && minutes < MINUTES_IN_HOUR) {
        m_minutes = minutes;
    }
    else {
        m_minutes = 0;
    }

    if (seconds >= 0 && seconds < SECONDS_IN_MINUTE) {
        m_seconds = seconds;
    }
    else {
        m_seconds = 0;
    }
}

int Clock::getHours() const {
    return m_hours;
}

int Clock::getMinutes() const {
    return m_minutes;
}

int Clock::getSeconds() const {
    return m_seconds;
}

/**
 * Incrementa en una hora el reloj; al llegar a 24 reinicia a 0 (00:00:00).
 */
void Clock::addHour() {
    m_hours = (m_hours + 1) % HOURS_IN_DAY;
}

/**
 * Incrementa en un minuto el reloj; al llegar a 60 reinicia a 0 e incrementa la hora.
 */
void Clock::addMinute() {
    m_minutes++;
    if (m_minutes >= MINUTES_IN_HOUR) {
        m_minutes = 0;
        addHour();
    }
}

/**
 * Incrementa en un segundo el reloj; al llegar a 60 reinicia a 0 e incrementa el minuto.
 */
void Clock::addSecond() {
    m_seconds++;
    if (m_seconds >= SECONDS_IN_MINUTE) {
        m_seconds = 0;
        addMinute();
    }
}

/**
 * Devuelve la hora formateada en ciclo de 12 horas (HH:MM:SS AM/PM),
 * asegurando que nunca supere las 12:59:59.
 */
std::string Clock::getFormatted12HourTime() const {
    int displayHour = m_hours % TWELVE_HOUR_CYCLE;
    if (displayHour == 0) {
        displayHour = TWELVE_HOUR_CYCLE; // 00:xx -> 12:xx AM; 12:xx -> 12:xx PM
    }

    std::string period = (m_hours < TWELVE_HOUR_CYCLE) ? "AM" : "PM";

    return twoDigitString(displayHour) + ":" +
        twoDigitString(m_minutes) + ":" +
        twoDigitString(m_seconds) + " " + period;
}

/**
 * Devuelve la hora formateada en ciclo internacional ISO 8601 de 24 horas (HH:MM:SS),
 * asegurando que nunca supere las 23:59:59.
 */
std::string Clock::getFormatted24HourTime() const {
    return twoDigitString(m_hours) + ":" +
        twoDigitString(m_minutes) + ":" +
        twoDigitString(m_seconds);
}

// ============================================================================
// Implementacion de funciones auxiliares modulares
// ============================================================================

/**
 * Convierte un entero entre 0 y 59 en una cadena de exactamente dos digitos
 * rellenando con cero a la izquierda cuando es menor que 10.
 */
std::string twoDigitString(int number) {
    std::ostringstream stream;
    stream << std::setw(2) << std::setfill('0') << number;
    return stream.str();
}

/**
 * Solicita y valida de forma defensiva un numero entero dentro de [minValue, maxValue].
 * Previene fallos de flujo ante entradas no numericas (Joyanes Aguilar, 2006, Cap. 5).
 */
int getValidatedIntInput(const std::string& prompt, int minValue, int maxValue) {
    int value = 0;
    bool isValid = false;

    while (!isValid) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= minValue && value <= maxValue) {
                isValid = true;
            }
            else {
                std::cout << "Error: Ingrese un valor entre " << minValue
                    << " y " << maxValue << ".\n";
            }
        }
        else {
            // Limpia el estado de error del flujo y descarta caracteres invalidos
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error: Entrada no valida. Por favor ingrese un numero entero.\n";
        }
    }

    return value;
}

/**
 * Captura la hora inicial del usuario (horas, minutos y segundos) y actualiza el reloj.
 */
void initializeClockFromUser(Clock& clock) {
    std::cout << "==========================================================\n";
    std::cout << "         CHADA TECH - CONFIGURACION INICIAL DE RELOJ      \n";
    std::cout << "==========================================================\n";

    int hours = getValidatedIntInput("Ingrese la hora inicial (0 - 23): ", 0, HOURS_IN_DAY - 1);
    int minutes = getValidatedIntInput("Ingrese los minutos iniciales (0 - 59): ", 0, MINUTES_IN_HOUR - 1);
    int seconds = getValidatedIntInput("Ingrese los segundos iniciales (0 - 59): ", 0, SECONDS_IN_MINUTE - 1);

    clock.setTime(hours, minutes, seconds);
    std::cout << "\n";
}

/**
 * Muestra simultaneamente ambos relojes (12 horas y 24 horas) uno al lado del otro,
 * cumpliendo con el formato visual exacto de los requisitos funcionales.
 */
void displayClocks(const Clock& clock) {
    const std::string border = "**************************";
    const std::string gap = "      ";

    std::cout << border << gap << border << "\n";
    std::cout << "*      12-Hour Clock     *" << gap << "*      24-Hour Clock     *\n";
    std::cout << "*      " << clock.getFormatted12HourTime() << "       *"
        << gap
        << "*        " << clock.getFormatted24HourTime() << "        *\n";
    std::cout << border << gap << border << "\n\n";
}

/**
 * Despliega el menu interactivo de opciones de usuario en consola.
 */
void displayMenu() {
    std::cout << "**************************\n";
    std::cout << "* 1 - Add One Hour       *\n";
    std::cout << "* 2 - Add One Minute     *\n";
    std::cout << "* 3 - Add One Second     *\n";
    std::cout << "* 4 - Exit Program       *\n";
    std::cout << "**************************\n";
}

/**
 * Ejecuta el ciclo principal del diagrama de flujo:
 * Mostrar menu -> Evaluar decision -> Actualizar tiempo -> Mostrar relojes.
 */
void processMenuLoop(Clock& clock) {
    int userChoice = 0;

    // Muestra el estado inicial de ambos relojes antes de la primera seleccion
    displayClocks(clock);

    while (userChoice != MENU_EXIT_OPTION) {
        displayMenu();
        userChoice = getValidatedIntInput("Seleccione una opcion (1 - 4): ", 1, MENU_EXIT_OPTION);
        std::cout << "\n";

        switch (userChoice) {
        case 1:
            clock.addHour();
            displayClocks(clock);
            break;
        case 2:
            clock.addMinute();
            displayClocks(clock);
            break;
        case 3:
            clock.addSecond();
            displayClocks(clock);
            break;
        case 4:
            std::cout << "Finalizando el programa Chada Tech Clocks. Hasta pronto.\n";
            break;
        default:
            break;
        }
    }
}