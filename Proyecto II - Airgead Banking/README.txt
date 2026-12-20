================================================================================
PROYECTO: APLICACION BANCARIA AIRGEAD BANKING - INTERES COMPUESTO (CS 210ES)
CLIENTE: Airgead Banking (en colaboracion con Chada Tech)
AUTOR: Oscar Arturo Lopez Rodriguez
FECHA: 29 de noviembre de 2026

================================================================================

1. DESCRIPCION DEL PROYECTO
--------------------------------------------------------------------------------
La aplicacion bancaria de Airgead Banking es un programa interactivo de consola
desarrollado en C++ bajo el paradigma de Programacion Orientada a Objetos (POO).
Su objetivo es ensenar a estudiantes conceptos fundamentales de responsabilidad
fiscal y el crecimiento del interes compuesto a lo largo del tiempo, permitiendo
comparar de forma visual como evolucionan sus ahorros con y sin aportaciones
mensuales adicionales.

El diseno cumple estrictamente con los requisitos funcionales de Airgead Banking,
el Documento de Estandares de Airgead Banking (2019) y los principios de diseno
modular de Joyanes Aguilar (2006).

2. FUNCIONAMIENTO Y ARQUITECTURA DEL PROGRAMA
--------------------------------------------------------------------------------
El proyecto se divide en tres archivos modulares independientes:

  a) InvestmentCalculator.h (Archivo de encabezado / Prototipo de clase):
     - Utiliza directivas de proteccion #ifndef / #define / #endif para evitar
       inclusiones multiples.
     - Define constantes simbolicas en mayusculas (MONTHS_PER_YEAR = 12 y
       PERCENT_DIVISOR = 100.0).
     - Encapsula los atributos privados con el prefijo m_ (m_initialInvestment,
       m_monthlyDeposit, m_annualInterest y m_numYears).
     - Declara los metodos publicos y auxiliares privados utilizando el prefijo
       t_ en todos sus parametros.

  b) InvestmentCalculator.cpp (Implementacion de la logica de negocio):
     - Validacion defensiva: Emplea bloques try/catch y excepciones estandar
       (std::invalid_argument) en los metodos mutadores (setters) para rechazar
       montos negativos, tasas iguales o menores a cero y entradas no numericas.
     - Calculo de interes compuesto mensual:
         Total = Monto de apertura + Deposito mensual
         Interes mensual = Total * ((Interes anual / 100.0) / 12.0)
         Saldo de cierre = Total + Interes mensual
     - Generacion de informes estaticos: Formatea con <iomanip> dos tablas
       anuales alineadas que muestran el ano, el saldo de fin de ano y los
       intereses devengados al final de cada ano, tanto sin depositos mensuales
       adicionales como con los depositos mensuales indicados por el usuario.

  c) main.cpp (Controlador principal):
     - Configura la pagina de codigos de consola en Windows (1252) mediante
       #ifdef _WIN32 para visualizar correctamente tildes y la letra 'ñ'.
     - Mantiene una logica minima actuando solo como controlador.
     - Instancia la clase InvestmentCalculator de forma segura con punteros
       inteligentes (std::make_unique<InvestmentCalculator>), evitando el uso de
       memoria dinamica sin procesar (new/delete).
     - Ejecuta un ciclo interactivo (S/N) para que el usuario pueda simular
       multiples escenarios con distintos montos, tasas de interes y plazos.

3. INSTRUCCIONES DE COMPILACION Y EJECUCION EN VISUAL STUDIO
--------------------------------------------------------------------------------
1. Abra Microsoft Visual Studio y cree un proyecto vacio de C++ (Empty Project).
2. Agregue "InvestmentCalculator.h" dentro de la carpeta Header Files.
3. Agregue "InvestmentCalculator.cpp" y "main.cpp" dentro de Source Files.
4. Compile la solucion presionando Ctrl + Shift + B (Build Solution).
5. Ejecute el programa presionando Ctrl + F5 (Start Without Debugging).

4. EJEMPLO DE USO (ENTRADAS Y SALIDAS EN CONSOLA)
--------------------------------------------------------------------------------
--- PANTALLA 1: SOLICITUD INICIAL DE DATOS ---
****************************************
********** Entrada de Datos ************
Inversión inicial: 
Depósito mensual: 
Interés anual: 
Número de años: 
Presione cualquier tecla para continuar . . .

--- CAPTURA DE VALORES DEL USUARIO ---
Ingrese Inversión inicial ($): 1.00
Ingrese Depósito mensual ($): 50.00
Ingrese Interés anual (%): 5
Ingrese Número de años: 5

--- PANTALLA 2: RESUMEN DE DATOS INGRESADOS ---
****************************************
********** Entrada de Datos ************
Inversión inicial:  $1.00
Depósito mensual:  $50.00
Interés anual:  %5
Número de años:  5
Presione cualquier tecla para continuar . . .

--- PANTALLA 3: RESULTADOS DE SALDOS E INTERESES COMPUESTOS ---

    Saldo e intereses sin depósitos mensuales adicionales
========================================================================
   Año      Saldo de fin de año    Intereses devengados al final del año
------------------------------------------------------------------------
     1                    $1.05                                    $0.05
     2                    $1.10                                    $0.05
     3                    $1.16                                    $0.06
     4                    $1.22                                    $0.06
     5                    $1.28                                    $0.06
========================================================================

    Saldo e intereses con depósitos mensuales adicionales
========================================================================
   Año      Saldo de fin de año    Intereses devengados al final del año
------------------------------------------------------------------------
     1                  $617.55                                   $16.55
     2                 $1265.65                                   $48.10
     3                 $1946.90                                   $81.25
     4                 $2663.01                                  $116.11
     5                 $3415.76                                  $152.75
========================================================================

¿Desea probar diferentes valores de inversión? (S/N): N

Gracias por utilizar la Calculadora de Inversiones de Airgead Banking. ¡Hasta pronto!

5. REFERENCIA BIBLIOGRAFICA
--------------------------------------------------------------------------------
Joyanes Aguilar, L. (2006). Programación en C++: algoritmos, estructuras de datos
    y objetos (2a ed.). McGraw-Hill España.
    https://elibro.net/es/ereader/snhu/50088?page=2
================================================================================