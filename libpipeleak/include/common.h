// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0

/**
 * @mainpage Biblioteca Pipeleak
 *
 * ## Introducción
 *
 * Biblioteca para validar o convertir niveles de Pipeleak. Para su uso, puede usar el parámetro
 * --help y obtener información de uso. O bien, puede revisar algunos de los ejemplos a continuación.
 *
 * ## Ejemplos
 *
 * La estructura general del comando es:
 *
 * ```
 * <accion> -i[t|b] <filename> -o[t|b] <filename>
 * ```
 *
 * Se puede omitir el archivo y la especificación del tipo. En dicho caso, se asumirá estándar.
 *
 * ### Validate:
 *
 * ```bash
 * pipeleak validate -it input00.txt -ob output00.bin
 * ```
 * Leerá y validará un nivel desde un archivo de texto y, posteriormente, guardará sus fugas en el archivo binario.
 * En caso de no tener fugas, el archivo quedará vacío.
 *
 * ```bash
 * pipeleak validate -ib -ot
 * ```
 * Leerá y validará un nivel desde un archivo cuyo tipo es determinado por su extensión y, posteriormente,
 * imprimirá sus fugas en la salida estándar de forma textual.
 * En caso de no tener fugas, se obtendrá la salida `solved`.
 *
 * ```bash
 * pipeleak validate -i input00.txt -o
 * ```
 * Leerá y validará un nivel desde la entrada estándar con formato binario y, posteriormente,
 * imprimirá sus fugas en la salida estándar.
 * En caso de no tener fugas, se obtendrá la salida `solved`.
 *
 * ### Convert:
 *
 * ```bash
 * pipeleak convert -it input00.txt -ob
 * ```
 * Leerá un nivel desde un archivo de texto y lo convertirá en formato binario, el cual se mostrará en la salida estándar.
 *
 * ```bash
 * pipeleak convert -ib input00.bin -ot output00.txt
 * ```
 * Leerá un nivel desde un archivo binario y lo convertirá en formato de texto, el cual se guardará en el archivo `output00.txt`.
 *
 * ```bash
 * pipeleak convert -i input00.bin -ot output00.txt
 * ```
 * Leerá un nivel desde un archivo cuyo tipo es determinado por su extensión y lo convertirá en formato de texto,
 * el cual se guardará en el archivo `output00.txt`.
 */

/**
 * @file common.h
 * @brief Contiene las subrutinas y funciones compartidas por los módulos de la librería.
 * @author Josías Orozco
 * @version 1.0
 */

#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

// Direcciones representadas de forma numerica.

/**
 * @def NORTH
 * @brief Representa el carácter N.
 */
#define NORTH 'N'

/**
 * @def SOUTH
 * @brief Representa el carácter S.
 */
#define SOUTH 'S'

/**
 * @def EAST
 * @brief Representa el carácter E.
 */
#define EAST 'E'

/**
 * @def WEST
 * @brief Representa el carácter W.
 */
#define WEST 'W'


/**
 * @struct pipe
 * @brief Representa una tubería con un ID y sus aperturas en direcciones cardinales.
 */
struct pipe {
  uint32_t id;  /**< ID de la tubería. */
  bool openings[4]; /**< Aperturas de la tubería (NORTH, EAST, SOUTH, WEST). */
};

/**
 * @struct hydrant
 * @brief Representa un hidrante con su posición en una matriz, así como su apertura.
 */
struct hydrant {
  uint32_t row_position; /**< Posición en las filas de la matriz. */
  uint32_t col_position; /**< Posición en las columnas de la matriz. */
  char facing; /**< Dirección de la apertura (N, E, S, W). */
};

/**
 * @struct drain
 * @brief Representa un drenaje con su posición en una matriz, así como su apertura.
 */
struct drain {
  uint32_t row_position; /**< Posición en las filas de la matriz */
  uint32_t col_position; /**< Posición en las columnas de la matriz. */
  char facing; /**< Dirección de la apertura (N, E, S, W). */
};

/** 
 * @typedef pipe_t
 * @brief Alias para el struct pipe.
 */
typedef struct pipe pipe_t;

/** 
 * @typedef hydrant_t
 * @brief Alias para el struct hydrant.
 */
typedef struct hydrant hydrant_t;

/** 
 * @typedef drain_t
 * @brief Alias para el struct drain.
 */
typedef struct drain drain_t;

/**
 * @struct level
 * @brief Representa un nivel del juego PipeLeak.
 *
 * Contiene las dimensiones del nivel, la cantidad de hidrantes y drenajes, 
 * así como la matriz de tuberías (`map`) y los arreglos de hidrantes y drenajes presentes en el nivel.
 */
struct level {
  uint32_t rows;  /**< Número de filas en la matriz del nivel. */
  uint32_t cols;  /**< Número de columnas en la matriz del nivel. */
  uint32_t hydrants_amount;  /**< Cantidad total de hidrantes en el nivel. */
  uint32_t drains_amount;  /**< Cantidad total de drenajes en el nivel. */

  pipe_t** map;  /**< Matriz bidimensional de tuberías. */
  hydrant_t* hydrants; /**< Arreglo con los hidrantes del nivel. */
  drain_t* drains; /**< Arreglo con los drenajes del nivel. */
};

/** 
 * @typedef level_t
 * @brief Alias para el struct level.
 */
typedef struct level level_t;


/**
 * @brief Función para crear un nivel de pipeleak a partir de una entrada textual (archivo o estándar).
 * @param file_name Dirección de un archivo.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int create_level_txt(const char* file_name, level_t* level);

/**
 * @brief Función para crear un nivel de pipeleak a partir de un archivo binario.
 * @param file_name Dirección de un archivo.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int create_level_bin_file(const char* file_name, level_t* level);

/**
 * @brief Función para crear un nivel de pipeleak a partir de una entrada estándar binaria.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int create_level_bin_standard(level_t* level);

/**
 * @brief Función para crear una matriz de pipes.
 * @param rows Cantidad de filas de la matriz.
 * @param cols Cantidad de columnas de la matriz.
 * @return Matriz de pipes.
 */
pipe_t** create_pipe_matrix(const uint32_t rows, const uint32_t cols);

/**
 * @brief Subrutina para liberar la memoria asignada a una matriz.
 * @param matrix Matriz a destruir.
 * @param rows Cantidad de filas de la matriz.
 */
void destroy_pipe_matrix(pipe_t** matrix, const uint32_t rows);

/**
 * @brief Función que crea una pipe a partir de un ID hexagonal.
 * @param pipe_id Número hexagonal que representa la ID de la pipe.
 * @return Pipe con openings dependiendo del ID.
 */
pipe_t id_to_pipe(const uint32_t pipe_id);

/**
 * @brief Subrutina para imprimir un unsigned int de 4 bytes en formato hex.
 * @param number Número a imprimir.
 * @param counter Referencia a un contador de bytes impresos.
 */
void print_hex_le(const uint32_t number, int* counter);

/**
 * @brief Función que lee números de 4 bytes little endian en formato hex.
 * @param error Referencia a una variable que almacena un error de ejecución.
 * @return Número unsigned int de 4 bytes.
 */
uint32_t read_hex_unsigned_int32(int* error);

#endif
