/*

 * Archivo: InvestmentCalculator.h

 * Proyecto: Airgead Banking - Calculadora de Interes Compuesto (CS 210ES Proyecto II)

 * Autor: Oscar Arturo Lopez Rodriguez

 * Organizacion: Chada Tech para Airgead Banking

 * Fecha: 29 de noviembre de 2026

 * Descripcion: Declaracion (prototipo) de la clase InvestmentCalculator que encapsula

 *              los datos de inversion y los metodos para calcular y mostrar los informes

 *              de saldo e intereses compuestos con y sin depositos mensuales adicionales.

 * Estandares: Documento de Estándares de Airgead Banking (2019) y Joyanes Aguilar (2006).

 */



#ifndef AIRGEAD_BANKING_INVESTMENT_CALCULATOR_H_

#define AIRGEAD_BANKING_INVESTMENT_CALCULATOR_H_



#include <string>



 // Clase que modela una inversion bancaria con capitalizacion mensual de intereses

class InvestmentCalculator {

public:

    // Constantes simbolicas de dominio financiero (en mayusculas segun estandar)

    static constexpr int MONTHS_PER_YEAR = 12;

    static constexpr double PERCENT_DIVISOR = 100.0;



    // Constructor por defecto: inicializa los atributos en valores seguros

    InvestmentCalculator();



    // Constructor parametrizado con prefijo t_ en parametros segun estandar Airgead Banking

    InvestmentCalculator(double t_initialInvestment, double t_monthlyDeposit,

        double t_annualInterest, int t_numYears);



    // Destructor virtual por defecto

    ~InvestmentCalculator() = default;



    // Metodos mutadores (setters) con validacion mediante excepciones

    void setInitialInvestment(double t_initialInvestment);

    void setMonthlyDeposit(double t_monthlyDeposit);

    void setAnnualInterest(double t_annualInterest);

    void setNumYears(int t_numYears);



    // Metodos accesores (getters) constantes para observacion segura de datos privados

    double getInitialInvestment() const;

    double getMonthlyDeposit() const;

    double getAnnualInterest() const;

    int getNumYears() const;



    // Muestra la pantalla inicial de solicitud de datos y captura valores validados

    void promptUserInput();



    // Muestra el resumen de los datos ingresados por el usuario

    void displayDataSummary() const;



    // Calcula y muestra el informe estatico SIN depositos mensuales adicionales

    void displayReportWithoutMonthlyDeposits() const;



    // Calcula y muestra el informe estatico CON depositos mensuales adicionales

    void displayReportWithMonthlyDeposits() const;



private:

    // Atributos privados con prefijo m_ (member) segun estandar Airgead Banking

    double m_initialInvestment; // Monto de inversion inicial en dolares (real positivo)

    double m_monthlyDeposit;    // Deposito mensual recurrente en dolares (real no negativo)

    double m_annualInterest;    // Tasa de interes anual nominal en porcentaje (real positivo)

    int m_numYears;             // Plazo de la inversion en anos (entero positivo)



    // Metodo auxiliar privado para imprimir encabezados y lineas separadoras de tabla

    void printReportHeader(const std::string& t_reportTitle) const;



    // Metodo auxiliar privado para imprimir una fila formateada de resultados anuales

    void printYearRow(int t_year, double t_yearEndBalance, double t_yearEndInterest) const;



    // Metodo auxiliar privado para pausar la ejecucion de forma portable ("Press any key...")

    void waitForKeyPress() const;

};



#endif // AIRGEAD_BANKING_INVESTMENT_CALCULATOR_H_#pragma once
