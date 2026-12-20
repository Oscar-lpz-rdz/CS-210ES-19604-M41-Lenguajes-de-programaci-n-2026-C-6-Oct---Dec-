========================================================================
7-3 PROYECTO III: SISTEMA DE SEGUIMIENTO DE ARTICULOS (CORNER GROCER)
========================================================================
Desarrollador: Oscar Arturo Lopez Rodriguez (Chada Tech)
Curso: CS 210ES - Lenguajes de Programacion (Southern New Hampshire University)
Referencia: Joyanes Aguilar, L. (2006). Programacion en C++: algoritmos,
            estructuras de datos y objetos (2.a ed.). McGraw-Hill Espana.

1. DESCRIPCION GENERAL DEL PROGRAMA
-----------------------------------
Aplicacion de consola en C++ disenada para Corner Grocer con el proposito
de analizar los registros cronologicos diarios de compras contenidos en
'CS210_Project_Three_Input_File.txt' y determinar la frecuencia de venta
de cada producto agricola para optimizar la distribucion de la tienda.

2. ARQUITECTURA Y ESTRUCTURA DE ARCHIVOS
----------------------------------------
El proyecto esta modularizado bajo el paradigma de Programacion Orientada
a Objetos (POO) y buenas practicas de la industria:

- RastreadorComestibles.h:
  Declaracion de la clase RastreadorComestibles con encapsulamiento en
  secciones private (mapa de frecuencias std::map<std::string, int>, rutas
  de archivos y metodos de normalizacion) y public (interfaz de carga,
  respaldo, busquedas y reportes).
- RastreadorComestibles.cpp:
  Implementacion de la lectura del archivo de entrada, creacion automatica
  del respaldo 'frequency.dat', normalizacion de texto (insensible a
  mayusculas/minusculas) y generacion de listas e histogramas.
- main.cpp:
  Orquestador principal que ejecuta la carga y respaldo inicial sin
  intervencion del usuario, administra el menu interactivo de 4 opciones y
  aplica validacion defensiva estricta de entradas y manejo de excepciones.
- CS210_Project_Three_Input_File.txt:
  Archivo de entrada con las 104 transacciones registradas durante el dia.
- frequency.dat:
  Archivo de respaldo generado automaticamente al iniciar el programa con
  cada articulo emparejado con su frecuencia numerica.

3. FUNCIONALIDADES PRINCIPALES
------------------------------
- Respaldo Automatico Inicial: Al arrancar el programa, se lee el archivo
  de entrada y se crea 'frequency.dat' de forma automatica.
- Opcion 1 (Buscar frecuencia de un articulo): Solicita el nombre de un
  producto, valida que sea una cadena alfabetica valida y muestra cuantas
  veces fue comprado.
- Opcion 2 (Lista de frecuencias): Imprime todos los articulos ordenados
  alfabeticamente junto con su cantidad numerica de compras.
- Opcion 3 (Histograma de frecuencias): Imprime cada articulo seguido de
  una barra visual de asteriscos (*) equivalente a su frecuencia.
- Opcion 4 (Salir del programa): Finaliza la ejecucion de manera limpia.
- Desafio Opcional (Validacion de entrada y control de errores): Rechaza
  opciones de menu no numericas, decimales, vacias o fuera de rango (1-4),
  asi como busquedas vacias o con caracteres invalidos, y captura errores
  de apertura/lectura de archivos mediante std::runtime_error.

4. INSTRUCCIONES DE COMPILACION Y EJECUCION
-------------------------------------------
1. Abra el archivo de solucion (.sln) en Microsoft Visual Studio.
2. Asegurese de que 'CS210_Project_Three_Input_File.txt' se encuentre en
   el directorio raiz del proyecto (junto a los archivos .cpp y .h).
3. Compile y ejecute el proyecto con Ctrl + F5 (Depurar > Iniciar sin
   depurar). El archivo 'frequency.dat' se creara automaticamente en el
   mismo directorio de trabajo.
========================================================================