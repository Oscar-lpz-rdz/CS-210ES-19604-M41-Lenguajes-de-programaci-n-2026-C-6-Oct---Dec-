/*
 * Archivo: InvestmentCalculator.cpp
 * Proyecto: Airgead Banking - Calculadora de Interes Compuesto (CS 210ES Proyecto II)
 * Autor: Oscar Arturo Lopez Rodriguez
 * Organizacion: Chada Tech para Airgead Banking
 * Fecha: 29 de noviembre de 2026
 * Descripcion: Implementacion de los metodos de la clase InvestmentCalculator.
 *              Aplica programacion defensiva (try/catch y excepciones), conversiones
 *              explicitas estilo C++ (static_cast), formateo tabular con iomanip y
 *              encapsulamiento estricto conforme a Joyanes Aguilar (2006) y Airgead Banking.
 */

#include "InvestmentCalculator.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <sstream>

 // Constructor por defecto: establece valores iniciales en cero
InvestmentCalculator::InvestmentCalculator()
    : m_initialInvestment(0.0),
    m_monthlyDeposit(0.0),
    m_annualInterest(0.0),
    m_numYears(0) {
}

// Constructor parametrizado: delega la validacion a los metodos setters
InvestmentCalculator::InvestmentCalculator(double t_initialInvestment, double t_monthlyDeposit,
    double t_annualInterest, int t_numYears)
    : m_initialInvestment(0.0),
    m_monthlyDeposit(0.0),
    m_annualInterest(0.0),
    m_numYears(0) {
    setInitialInvestment(t_initialInvestment);
    setMonthlyDeposit(t_monthlyDeposit);
    setAnnualInterest(t_annualInterest);
    setNumYears(t_numYears);
}

// Establece el monto de inversion inicial verificando que sea un numero real positivo (> 0)
void InvestmentCalculator::setInitialInvestment(double t_initialInvestment) {
    if (t_initialInvestment <= 0.0) {
        throw std::invalid_argument("Error: El monto de inversión inicial debe ser un número positivo mayor que 0.");
    }
    m_initialInvestment = t_initialInvestment;
}

// Establece el deposito mensual verificando que no sea negativo (>= 0)
void InvestmentCalculator::setMonthlyDeposit(double t_monthlyDeposit) {
    if (t_monthlyDeposit < 0.0) {
        throw std::invalid_argument("Error: El depósito mensual no puede ser un valor negativo.");
    }
    m_monthlyDeposit = t_monthlyDeposit;
}

// Establece el interes anual verificando que sea un numero real positivo (> 0)
void InvestmentCalculator::setAnnualInterest(double t_annualInterest) {
    if (t_annualInterest <= 0.0) {
        throw std::invalid_argument("Error: La tasa de interés anual debe ser mayor que 0.");
    }
    m_annualInterest = t_annualInterest;
}

// Establece el numero de anos verificando que sea un entero positivo (>= 1)
void InvestmentCalculator::setNumYears(int t_numYears) {
    if (t_numYears <= 0) {
        throw std::invalid_argument("Error: El número de años debe ser un entero positivo mayor o igual a 1.");
    }
    m_numYears = t_numYears;
}

// Retorna el monto de inversion inicial
double InvestmentCalculator::getInitialInvestment() const {
    return m_initialInvestment;
}

// Retorna el deposito mensual
double InvestmentCalculator::getMonthlyDeposit() const {
    return m_monthlyDeposit;
}

// Retorna la tasa de interes anual
double InvestmentCalculator::getAnnualInterest() const {
    return m_annualInterest;
}

// Retorna el numero de anos de la inversion
int InvestmentCalculator::getNumYears() const {
    return m_numYears;
}

// Solicita, lee y valida cada dato de entrada del usuario en consola
void InvestmentCalculator::promptUserInput() {
    double inputInitial = 0.0;
    double inputMonthly = 0.0;
    double inputInterest = 0.0;
    int inputYears = 0;

    // Pantalla inicial de solicitud de datos (Requisito Funcional 1)
    std::cout << "****************************************" << std::endl;
    std::cout << "********** Entrada de Datos ************" << std::endl;
    std::cout << "Inversión inicial: " << std::endl;
    std::cout << "Depósito mensual: " << std::endl;
    std::cout << "Interés anual: " << std::endl;
    std::cout << "Número de años: " << std::endl;
    std::cout << "Presione cualquier tecla para continuar . . ." << std::endl;
    waitForKeyPress();

    // Captura y validacion de la inversion inicial mediante bloque try/catch
    while (true) {
        try {
            std::cout << "\nIngrese Inversión inicial ($): ";
            if (!(std::cin >> inputInitial)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw std::invalid_argument("Entrada no válida. Por favor ingrese un número real.");
            }
            setInitialInvestment(inputInitial);
            break;
        }
        catch (const std::invalid_argument& t_exception) {
            std::cerr << t_exception.what() << std::endl;
        }
    }

    // Captura y validacion del deposito mensual
    while (true) {
        try {
            std::cout << "Ingrese Depósito mensual ($): ";
            if (!(std::cin >> inputMonthly)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw std::invalid_argument("Entrada no válida. Por favor ingrese un número real.");
            }
            setMonthlyDeposit(inputMonthly);
            break;
        }
        catch (const std::invalid_argument& t_exception) {
            std::cerr << t_exception.what() << std::endl;
        }
    }

    // Captura y validacion de la tasa de interes anual
    while (true) {
        try {
            std::cout << "Ingrese Interés anual (%): ";
            if (!(std::cin >> inputInterest)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw std::invalid_argument("Entrada no válida. Por favor ingrese un número real.");
            }
            setAnnualInterest(inputInterest);
            break;
        }
        catch (const std::invalid_argument& t_exception) {
            std::cerr << t_exception.what() << std::endl;
        }
    }

    // Captura y validacion del numero de anos
    while (true) {
        try {
            std::cout << "Ingrese Número de años: ";
            if (!(std::cin >> inputYears)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw std::invalid_argument("Entrada no válida. Por favor ingrese un número entero.");
            }
            setNumYears(inputYears);
            break;
        }
        catch (const std::invalid_argument& t_exception) {
            std::cerr << t_exception.what() << std::endl;
        }
    }

    // Limpia el salto de linea pendiente antes de mostrar el resumen y pausar
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    displayDataSummary();
}

// Muestra los valores ingresados con formato monetario y porcentual (Requisito Funcional 1)
void InvestmentCalculator::displayDataSummary() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n****************************************" << std::endl;
    std::cout << "********** Entrada de Datos ************" << std::endl;
    std::cout << "Inversión inicial:  $" << m_initialInvestment << std::endl;
    std::cout << "Depósito mensual:  $" << m_monthlyDeposit << std::endl;
    // Se muestra el interes anual conforme al formato de la especificacion
    std::cout << "Interés anual:  %" << std::defaultfloat << m_annualInterest
        << std::fixed << std::setprecision(2) << std::endl;
    std::cout << "Número de años:  " << m_numYears << std::endl;
    std::cout << "Presione cualquier tecla para continuar . . ." << std::endl;
    waitForKeyPress();
}

// Calcula y despliega el informe anual SIN depositos mensuales adicionales (Requisito Funcional 2)
void InvestmentCalculator::displayReportWithoutMonthlyDeposits() const {
    printReportHeader("Saldo e intereses sin depósitos mensuales adicionales");

    double openingBalance = m_initialInvestment;
    // Tasa mensual calculada con conversion explicita static_cast estilo C++
    const double monthlyInterestRate =
        (m_annualInterest / PERCENT_DIVISOR) / static_cast<double>(MONTHS_PER_YEAR);

    // Iteracion externa por cada ano de inversion
    for (int year = 1; year <= m_numYears; ++year) {
        double yearEndEarnedInterest = 0.0;

        // Iteracion interna de 12 meses para capitalizacion mensual compuesta
        for (int month = 1; month <= MONTHS_PER_YEAR; ++month) {
            double monthlyInterest = openingBalance * monthlyInterestRate;
            yearEndEarnedInterest += monthlyInterest;
            openingBalance += monthlyInterest;
        }

        printYearRow(year, openingBalance, yearEndEarnedInterest);
    }
    std::cout << "========================================================================" << std::endl;
}

// Calcula y despliega el informe anual CON depositos mensuales adicionales (Requisito Funcional 2 y 4)
void InvestmentCalculator::displayReportWithMonthlyDeposits() const {
    printReportHeader("Saldo e intereses con depósitos mensuales adicionales");

    double openingBalance = m_initialInvestment;
    // Tasa mensual compuesta: (Interes Anual / 100) / 12
    const double monthlyInterestRate =
        (m_annualInterest / PERCENT_DIVISOR) / static_cast<double>(MONTHS_PER_YEAR);

    // Iteracion externa por cada ano de inversion
    for (int year = 1; year <= m_numYears; ++year) {
        double yearEndEarnedInterest = 0.0;

        // Iteracion interna de 12 meses aplicando la formula de Airgead Banking:
        // Total = Monto de apertura + Cantidad depositada
        // Interes = Total * ((Tipo de interes / 100) / 12)
        // Saldo de cierre = Total + Interes
        for (int month = 1; month <= MONTHS_PER_YEAR; ++month) {
            double totalAmount = openingBalance + m_monthlyDeposit;
            double monthlyInterest = totalAmount * monthlyInterestRate;
            yearEndEarnedInterest += monthlyInterest;
            openingBalance = totalAmount + monthlyInterest;
        }

        printYearRow(year, openingBalance, yearEndEarnedInterest);
    }
    std::cout << "========================================================================" << std::endl;
}

// Imprime el encabezado estilizado y alineado de cada informe estatico
void InvestmentCalculator::printReportHeader(const std::string& t_reportTitle) const {
    std::cout << "\n    " << t_reportTitle << std::endl;
    std::cout << "========================================================================" << std::endl;
    std::cout << std::right
        << std::setw(6) << "Año"
        << std::setw(25) << "Saldo de fin de año"
        << std::setw(41) << "Intereses devengados al final del año" << std::endl;
    std::cout << "------------------------------------------------------------------------" << std::endl;
}

// Imprime una fila anual con alineacion tabular y precision de dos decimales
void InvestmentCalculator::printYearRow(int t_year, double t_yearEndBalance, double t_yearEndInterest) const {
    std::ostringstream balanceStream;
    std::ostringstream interestStream;

    balanceStream << "$" << std::fixed << std::setprecision(2) << t_yearEndBalance;
    interestStream << "$" << std::fixed << std::setprecision(2) << t_yearEndInterest;

    std::cout << std::right
        << std::setw(6) << t_year
        << std::setw(25) << balanceStream.str()
        << std::setw(41) << interestStream.str() << std::endl;
}

// Espera a que el usuario presione Enter/tecla de forma portable entre Windows y Linux
void InvestmentCalculator::waitForKeyPress() const {
    std::cin.get();
}