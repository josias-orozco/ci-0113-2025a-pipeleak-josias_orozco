// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0

/**
 * @file convert.h
 * @brief Módulo con funciones para convertir niveles de un formato a otro.
 * @author Josías Orozco
 * @version 1.0
 */
#include <stdbool.h>
#include <common.h>


/**
 * @brief Función para convertir un nivel a texto (estandar o archivo).
 * @param file_name Dirección del archivo de entrada.
 * @param file_output Dirección del archivo de salida.
 * @param ib Booleano que indica si la entrada es binaria o no.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int convert_to_text(char* file_name, char* file_output, bool ib,
  level_t* level);

/**
 * @brief Función para convertir un nivel a binario en salida estándar.
 * @param file_name Dirección del archivo de entrada.
 * @param ib Booleano que indica si la entrada es binaria o no.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int convert_to_binary_standard(char* file_name, bool ib,
  level_t* level);

/**
 * @brief Función para convertir un nivel a un archivo binario.
 * @param file_name Dirección del archivo de entrada.
 * @param file_output Dirección del archivo de salida.
 * @param ib Booleano que indica si la entrada es binaria o no.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int convert_to_binary_file(char* file_name, char* file_output, bool ib,
  level_t* level);
