================================================================================
PROYECTO I: CHADA TECH CLOCKS (RELOJ DUAL DE 12 Y 24 HORAS - ISO 8601)
================================================================================
Autor:          Oscar Arturo Lopez Rodriguez
Institucion:    Southern New Hampshire University (SNHU)
Curso:          CS 210 - Lenguajes de Programacion
Fecha:          15 de noviembre de 2026
Entorno:        C++ (Estandar C++11 o superior) / Microsoft Visual Studio
================================================================================

1. DESCRIPCION GENERAL DEL PROYECTO
--------------------------------------------------------------------------------
Este proyecto implementa una aplicacion de consola orientada a objetos y
estructurada modularmente en C++ para Chada Tech. Su objetivo es cumplir con la
norma internacional ISO 8601 mostrando de manera simultanea (lado a lado) un
reloj en formato estandar de 12 horas (AM/PM) y un reloj en formato internacional
de 24 horas.

El usuario configura una hora inicial valida y posteriormente interactua con un
menu ciclico que permite incrementar horas, minutos o segundos en tiempo de
ejecucion, recalculando automaticamente los desbordamientos (rollover) de
segundos a minutos, de minutos a horas y de ciclo diario (23:59:59 -> 00:00:00
y 12:59:59 -> 01:00:00).

2. ARQUITECTURA Y ESTRUCTURA DE ARCHIVOS
--------------------------------------------------------------------------------
Siguiendo el principio de diseno descendente y separacion entre interfaz e
implementacion recomendado por Joyanes Aguilar (2006), el proyecto se divide en
tres archivos fuente principales:

  - Clock.h
    Archivo de cabecera con guardas de inclusion (#ifndef / #define / #endif).
    Define las constantes simbolicas del dominio temporal, la declaracion de la
    clase Clock (atributos privados y metodos publicos) y los prototipos de las
    funciones auxiliares de entrada, formateo y salida en consola.

  - Clock.cpp
    Archivo de implementacion que contiene la logica de los metodos de la clase
    Clock (calculo de desbordamiento, conversion a formato 12h y 24h) y las
    funciones modulares de validacion defensiva de entradas, renderizado
    simultaneo de ambos relojes y control del bucle del menu.

  - Proyecto I por Oscar Arturo López Rodríguez main.cpp
    Punto de entrada minimalista del programa. Instancia el objeto Clock e
    invoca unicamente las funciones de alto nivel initializeClockFromUser() y
    processMenuLoop(), cumpliendo con la directriz de mantener main() limpio y
    con la menor cantidad de codigo posible.

  - README.txt
    Documentacion tecnica del proyecto, instrucciones de compilacion, guia de
    uso y referencia bibliografica.

3. BUENAS PRACTICAS APLICADAS (JOYANES AGUILAR, 2006, CAPS. 1-11)
--------------------------------------------------------------------------------
  a) Modularidad y descomposicion funcional (Cap. 6): Cada tarea posee una
     funcion especifica y cohesiva (twoDigitString, getValidatedIntInput,
     initializeClockFromUser, displayClocks, displayMenu, processMenuLoop).
  b) Constantes simbolicas y legibilidad (Cap. 2): Se eliminan numeros magicos
     mediante constantes explicitas (HOURS_IN_DAY, TWELVE_HOUR_CYCLE,
     MINUTES_IN_HOUR, SECONDS_IN_MINUTE, MENU_EXIT_OPTION).
  c) Validacion defensiva de entradas (Caps. 4 y 5): La funcion
     getValidatedIntInput() protege el flujo std::cin frente a caracteres no
     numericos o valores fuera de rango mediante cin.clear() y cin.ignore().
  d) Seguridad de datos mediante calificadores const (Cap. 6): Los metodos
     consultores y parametros de solo lectura utilizan const para garantizar
     que la visualizacion no altere el estado interno del reloj.
  e) Encapsulamiento y organizacion en cabeceras (Caps. 7-11): Separacion limpia
     entre declaraciones (.h) y definiciones (.cpp) con encabezados documentados.

4. INSTRUCCIONES DE COMPILACION Y EJECUCION
--------------------------------------------------------------------------------
Opcion A - Microsoft Visual Studio (Windows):
  1. Abra Visual Studio y seleccione "Crear un proyecto nuevo" -> "Aplicacion de
     consola" en C++.
  2. Agregue Clock.h a la carpeta "Archivos de encabezado" (Header Files).
  3. Agregue Clock.cpp y "Proyecto I por Oscar Arturo López Rodríguez main.cpp"
     a la carpeta "Archivos de origen" (Source Files).
  4. Compile la solucion con Ctrl + Shift + B y ejecutela con Ctrl + F5.

Opcion B - Compilador g++ (Linea de comandos / MinGW / Linux):
  1. Abra una terminal en el directorio donde se encuentran los archivos.
  2. Ejecute el comando:
     g++ -std=c++11 -Wall -Wextra "Proyecto I por Oscar Arturo López Rodríguez main.cpp" Clock.cpp -o ChadaTechClocks
  3. Ejecute el binario generado:
     ./ChadaTechClocks   (en Linux/macOS)
     ChadaTechClocks.exe (en Windows)

5. MANUAL DE USO Y FLUJO DE EJECUCION
--------------------------------------------------------------------------------
  1. Al iniciar, ingrese la hora inicial (0-23), minutos (0-59) y segundos (0-59).
  2. El sistema desplegara ambos relojes simultaneamente uno al lado del otro.
  3. Utilice el menu numerico para operar el reloj:
       1 - Add One Hour   : Suma 1 hora a ambos relojes.
       2 - Add One Minute : Suma 1 minuto (incrementa hora si pasa de 59).
       3 - Add One Second : Suma 1 segundo (incrementa minuto/hora si pasa de 59).
       4 - Exit Program   : Finaliza de manera segura la ejecucion del programa.

6. REFERENCIA BIBLIOGRAFICA
--------------------------------------------------------------------------------
Joyanes Aguilar, L. (2006). Programacion en C++: algoritmos, estructuras de
    datos y objetos (2.a ed., Caps. 1-11). McGraw-Hill Espana.
    https://elibro.net/es/ereader/snhu/50088?page=1
================================================================================