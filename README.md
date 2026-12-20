# Portafolio de Ciencias de la Computación — CS 210ES

### Proyectos de Programación en C++ (Chada Tech | SNHU)

| Campo | Detalle |
| :--- | :--- |
| **Autor** | Oscar Arturo López Rodríguez |
| **Curso** | CS-210ES-19604-M41 — Lenguajes de Programación |
| **Institución** | Southern New Hampshire University (SNHU) |
| **Periodo** | 2026 C-6 (Octubre – Diciembre de 2026) |
| **Lenguaje / Estándar** | C++ (C++11 / C++14 / C++20) — Microsoft Visual Studio |
| **Repositorio** | [CS-210ES-19604-M41-Lenguajes-de-programaci-n-2026-C-6-Oct---Dec-](https://github.com/Oscar-lpz-rdz/CS-210ES-19604-M41-Lenguajes-de-programaci-n-2026-C-6-Oct---Dec-) |

---

## 1. Proyectos incluidos en el portafolio

| Proyecto | Módulo | Aplicación | Conceptos clave en C++ | Carpeta |
| :--- | :---: | :--- | :--- | :--- |
| **Proyecto I** | 3 | **Chada Tech Clocks** (Reloj dual 12h / 24h ISO 8601) | Clase `Clock`, encapsulamiento, `const`, constantes simbólicas, validación en `std::cin` | [`Proyecto I - Chada Tech Clocks/`](Proyecto%20I%20-%20Chada%20Tech%20Clocks) |
| **Proyecto II** | 5 | **Airgead Banking** (Calculadora de interés compuesto) | Clase `InvestmentCalculator`, `std::make_unique`, excepciones `std::invalid_argument`, formato `<iomanip>`, estándares `m_`/`t_` | [`Proyecto II - Airgead Banking/`](Proyecto%20II%20-%20Airgead%20Banking) |
| **Proyecto III (Final)** | 7 | **Corner Grocer** (Rastreador de frecuencia de artículos) | Clase `RastreadorComestibles`, `std::map`, flujos `ifstream`/`ofstream`, respaldo automático `frequency.dat`, validación léxica | [`Proyecto III - Corner Grocer/`](Proyecto%20III%20-%20Corner%20Grocer) |

---

## 2. Reflexión de portafolio (Proyecto final seleccionado: 7-3 Proyecto III — Corner Grocer)

### Resuma el Proyecto final y qué problema estaba resolviendo.

El Proyecto Final (**7-3 Proyecto III: Corner Grocer**) consistió en diseñar e implementar una aplicación de consola modular en **C++** bajo el paradigma de **Programación Orientada a Objetos (POO)** para la tienda *Corner Grocer* en el escenario de *Chada Tech*. El negocio necesitaba analizar los registros cronológicos diarios de compras guardados en el archivo de texto `CS210_Project_Three_Input_File.txt` (104 transacciones correspondientes a 20 artículos agrícolas distintos) para identificar qué productos se compran con mayor o menor frecuencia y reorganizar de forma estratégica la distribución física de su sección de productos.

Para resolver este problema, el programa lee automáticamente el archivo de entrada al iniciar, contabiliza las frecuencias con un contenedor asociativo `std::map<std::string, int>`, genera sin intervención del usuario el archivo de respaldo `frequency.dat` y ofrece un menú interactivo de cuatro opciones: (1) consultar la frecuencia de un artículo específico sin distinción entre mayúsculas y minúsculas, (2) imprimir la lista completa ordenada alfabéticamente con sus frecuencias numéricas, (3) desplegar un histograma textual mediante asteriscos (`*`) y (4) salir del programa de forma controlada.

De manera complementaria, este repositorio incluye los dos proyectos previos del curso que cimentaron esa arquitectura: **Proyecto I (Chada Tech Clocks)**, enfocado en relojes sincronizados de 12 y 24 horas bajo ISO 8601, y **Proyecto II (Airgead Banking)**, enfocado en cálculo de interés compuesto con punteros inteligentes (`std::make_unique`) y estándares corporativos estrictos.

---

### ¿Qué hizo particularmente bien?

* **Arquitectura orientada a objetos y encapsulamiento:** Separé la declaración, la implementación y el controlador principal en tres archivos (`RastreadorComestibles.h`, `RastreadorComestibles.cpp` y `main.cpp`). La clase `RastreadorComestibles` protege en su sección `private` las rutas de archivos, el mapa `frecuenciasArticulos` y los métodos auxiliares de limpieza, mientras que su interfaz `public` marca como `const` todos los métodos que no modifican el estado interno (`generarArchivoRespaldo`, `obtenerFrecuenciaArticulo`, `imprimirListaFrecuencias`, `imprimirHistograma`, `esNombreArticuloValido` y `obtenerTotalArticulosUnicos`).
* **Uso adecuado de `std::map` y normalización de cadenas:** Utilizar `std::map<std::string, int>` mantiene los 20 productos ordenados alfabéticamente de manera automática con complejidad logarítmica $O(\log n)$. Además, implementé `recortarEspacios()` y `normalizarNombreArticulo()` para limpiar espacios laterales y convertir entradas como `"spinach"` o `"SPINACH"` a `"Spinach"`, garantizando búsquedas consistentes.
* **Validación defensiva de entradas y manejo de excepciones (Desafío Opcional):** En `main.cpp`, `leerOpcionMenuValidada()` lee líneas completas con `std::getline()`, descarta entradas vacías, rechaza caracteres no numéricos (como `"1abc"`, `"-1"` o `"2.5"`) y controla el rango `[1, 4]` mediante `std::stoi()` dentro de un bloque `try/catch`. Por su parte, `esNombreArticuloValido()` verifica que las búsquedas contengan letras válidas, y `std::runtime_error` protege fallos de apertura, lectura, escritura o archivos vacíos.
* **Documentación y soporte de consola:** Incluí encabezados documentales, comentarios precisos y soporte de consola UTF-8 en Windows (`SetConsoleOutputCP(CP_UTF8)` con `#define NOMINMAX`), respaldados por el informe ilustrado en [7-3 Proyecto III.pdf](Proyecto%20III%20-%20Corner%20Grocer/7-3%20Proyecto%20III.pdf).

---

### ¿Dónde podría mejorar su código? ¿Cómo estas mejoras harían que el código fuera más eficiente, seguro, entre otros?

* **Limpieza de directivas de preprocesador:** En la línea 53 de `RastreadorComestibles.h` quedó `#pragma once` como comentario al final de `#endif // RASTREADOR_COMESTIBLES_H #pragma once`; corregirlo dejándolo únicamente como comentario de cierre del `#ifndef` (o colocando `#pragma once` arriba) mantendría las guardas de inclusión totalmente limpias.
* **Eficiencia con volúmenes grandes de datos:** `std::map` es ideal para este catálogo porque mantiene el orden alfabético en $O(\log n)$, pero si el supermercado procesara miles de productos distintos donde la consulta individual (Opción 1) fuera la operación dominante, usar `std::unordered_map` reduciría las búsquedas e inserciones a $O(1)$ promedio y solo se ordenaría al imprimir los reportes. Asimismo, emplear `std::string_view` en parámetros de solo lectura (aprovechando C++20) evitaría copias innecesarias de cadenas.
* **Seguridad en entradas multilingües e integridad de flujo:** La función `esNombreArticuloValido()` utiliza `std::isalpha()` con la configuración regional estándar, por lo que rechazaría letras acentuadas o la `ñ` si el catálogo cambiara al español; implementar validación compatible con UTF-8 haría el programa más robusto. También convendría validar `archivoEntrada.bad()` tras el ciclo de lectura para distinguir fin de archivo normal de un fallo físico de lectura.
* **Desacoplamiento para pruebas unitarias:** Inyectar `std::ostream&` (por defecto `std::cout`) en los métodos de impresión permitiría escribir pruebas unitarias automatizadas para verificar tanto las salidas formateadas como los casos borde (archivo ausente, archivo vacío o artículo inexistente) sin acoplar la clase a la consola.

---

### ¿Qué partes del código le resultaron más difíciles de escribir y cómo lo superó? ¿Qué herramientas o recursos agregará a su red de apoyo?

La parte más retadora fue diseñar una **validación de entradas verdaderamente segura** en `leerOpcionMenuValidada()` y en la normalización de texto. En C++, leer directamente con `std::cin >> opcion` falla o deja basura en el búfer cuando el usuario escribe decimales, espacios o cadenas mixtas como `"1abc"`. Lo superé cambiando toda la captura a `std::getline()`, recortando espacios manualmente con `find_first_not_of` / `find_last_not_of`, validando carácter por carácter con `std::isdigit(static_cast<unsigned char>(c))` (para evitar comportamiento indefinido con `char` con signo) y protegiendo la conversión numérica con `try/catch`. También fue clave cuidar la gestión de flujos de archivos (`archivoSalida.good()`) y la macro `NOMINMAX` al incluir `<windows.h>`.

Para seguir fortaleciendo mi red de apoyo técnico agregaré:
* La documentación oficial de referencia **cppreference.com** y las **C++ Core Guidelines**.
* El depurador paso a paso y las advertencias estrictas de **Microsoft Visual Studio** (`/W4`, `SDLCheck`).
* Un framework de pruebas unitarias como **GoogleTest** o **Catch2**, junto con **Git y GitHub** para versionar cambios y revisiones de código.

---

### ¿Qué habilidades de este Proyecto final en particular puede usar en otros proyectos o cursos?

* **Diseño modular y POO en C++:** Separación limpia entre archivos de cabecera (`.h`), implementación (`.cpp`) y controlador (`main.cpp`), aplicada de forma progresiva desde `Clock` (Proyecto I) e `InvestmentCalculator` (Proyecto II) hasta `RastreadorComestibles` (Proyecto III).
* **Uso de contenedores de la STL y gestión segura de memoria:** Selección fundamentada de estructuras asociativas (`std::map`) y punteros inteligentes (`std::make_unique` en Proyecto II) sin memoria dinámica cruda.
* **Manejo seguro de archivos y excepciones:** Lectura secuencial con `std::ifstream`, generación automática de respaldos con `std::ofstream` y propagación controlada de errores con `std::runtime_error` / `std::invalid_argument`.
* **Validación defensiva y calidad de código:** Uso de `const`-correctness, sanitización de cadenas, prevención de fallos en tiempo de ejecución y documentación técnica profesional.

---

### ¿Cómo hizo que este programa fuera mantenible, legible y adaptable?

* **Mantenible:** Dividí el código por responsabilidades claras (`main.cpp` gestiona únicamente el menú e interacción con el usuario, mientras `RastreadorComestibles` encapsula toda la lógica de negocio y persistencia) y concentré la limpieza y capitalización en métodos privados reutilizables (`recortarEspacios` y `normalizarNombreArticulo`).
* **Legible:** Apliqué convenciones de nomenclatura descriptivas en español consistentes en clases, atributos y funciones (`frecuenciasArticulos`, `obtenerFrecuenciaArticulo`, `cargarDatosDesdeArchivo`), bloques de cabecera en cada archivo y comentarios concisos que explican el propósito de las decisiones técnicas no obvias.
* **Adaptable:** Diseñé el constructor de `RastreadorComestibles` parametrizado con valores por defecto (`CS210_Project_Three_Input_File.txt` y `frequency.dat`), lo que permite reutilizar la clase con otros archivos de entrada o respaldo sin modificar su código interno ni acoplar rutas fijas.

---

## 3. Estructura y compilación por proyecto

### 1) `Proyecto I - Chada Tech Clocks/`
* **Solución:** `Proyecto I por Oscar Arturo López Rodríguez.sln`
* **Código fuente:** `Proyecto I por Oscar Arturo López Rodríguez/` (`Clock.h`, `Clock.cpp`, `Proyecto I por Oscar Arturo López Rodríguez main.cpp`)
* **Compilación rápida (`g++`):**
  ```bash
  cd "Proyecto I - Chada Tech Clocks/Proyecto I por Oscar Arturo López Rodríguez"
  g++ -std=c++11 -Wall -Wextra "Proyecto I por Oscar Arturo López Rodríguez main.cpp" Clock.cpp -o chada_clocks
  ```

### 2) `Proyecto II - Airgead Banking/`
* **Solución:** `Proyecto II.sln`
* **Código fuente:** `Proyecto II/` (`InvestmentCalculator.h`, `InvestmentCalculator.cpp`, `main.cpp`)
* **Documentación:** `5-3 Proyecto II Pseudocodigo.pdf` y `5-3 Proyecto II Pseudocodigo.docx`
* **Compilación rápida (`g++`):**
  ```bash
  cd "Proyecto II - Airgead Banking/Proyecto II"
  g++ -std=c++14 -Wall -Wextra main.cpp InvestmentCalculator.cpp -o airgead_banking
  ```

### 3) `Proyecto III - Corner Grocer/` (Proyecto Final)
* **Solución:** `7-3 Proyecto III.slnx`
* **Código fuente y datos:** `main/` (`RastreadorComestibles.h`, `RastreadorComestibles.cpp`, `main.cpp`, `CS210_Project_Three_Input_File.txt`, `frequency.dat`)
* **Documentación:** `7-3 Proyecto III.pdf` y `7-3 Proyecto III.docx`
* **Compilación rápida (`g++`):**
  ```bash
  cd "Proyecto III - Corner Grocer/main"
  g++ -std=c++20 -Wall -Wextra main.cpp RastreadorComestibles.cpp -o corner_grocer
  ```

---

## 4. Referencia bibliográfica

Joyanes Aguilar, L. (2006). *Programación en C++: algoritmos, estructuras de datos y objetos* (2.ª ed.). McGraw-Hill España. https://elibro.net/es/ereader/snhu/50088?page=1
