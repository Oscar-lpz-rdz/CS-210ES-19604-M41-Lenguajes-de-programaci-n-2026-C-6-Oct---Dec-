/*
 * Archivo: main.cpp
 * Proyecto: Airgead Banking - Calculadora de Interes Compuesto (CS 210ES Proyecto II)
 * Autor: Oscar Arturo Lopez Rodriguez
 * Organizacion: Chada Tech para Airgead Banking
 * Fecha: 29 de noviembre de 2026
 * Descripcion: Punto de entrada principal de la aplicacion. Mantiene una logica minima
 *              actuando unicamente como controlador que instancia InvestmentCalculator
 *              mediante punteros inteligentes (std::unique_ptr) sin memoria sin procesar,
 *              y permite al usuario probar multiples escenarios de inversion.
 * Estandares: Documento de Estándares de Airgead Banking (2019) y Joyanes Aguilar (2006).
 */

#include "InvestmentCalculator.h"
#include <iostream>
#include <memory>
#include <limits>
#include <cctype>
#include <stdexcept>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    // Configura la pagina de codigos de la consola de Windows a 1252 (ANSI) para mostrar tildes y la ñ
    SetConsoleOutputCP(1252);
    SetConsoleCP(1252);
#endif

    try {
        // Instanciacion segura del objeto usando std::make_unique (sin new/delete crudos)
        auto calculator = std::make_unique<InvestmentCalculator>();
        char userChoice = 'S';

        // Ciclo principal que permite probar distintos montos, tasas y anos (Requisito 3)
        while (std::toupper(static_cast<unsigned char>(userChoice)) == 'S') {
            // 1. Solicitar y validar los parametros de inversion del usuario
            calculator->promptUserInput();

            // 2. Generar y mostrar el informe sin depositos mensuales adicionales
            calculator->displayReportWithoutMonthlyDeposits();

            // 3. Generar y mostrar el informe con depositos mensuales adicionales
            calculator->displayReportWithMonthlyDeposits();

            // 4. Consultar si el usuario desea simular otro escenario financiero
            std::cout << "\n¿Desea probar diferentes valores de inversión? (S/N): ";
            std::cin >> userChoice;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << std::endl;
        }

        std::cout << "Gracias por utilizar la Calculadora de Inversiones de Airgead Banking. ¡Hasta pronto!" << std::endl;
    }
    catch (const std::exception& t_exception) {
        // Manejo seguro de cualquier excepcion no controlada para evitar fallos abruptos
        std::cerr << "Error crítico en la aplicación: " << t_exception.what() << std::endl;
        return 1;
    }

    return 0;
}