// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0

/**
 * @file validate.h
 * @brief Módulo con funciones para validar un nivel de pipeleak.
 * @author Josías Orozco
 * @version 1.0
 */
#ifndef VALIDATE_H
#define VALIDATE_H

#include <stdbool.h>
#include <common.h>
#include <stdint.h>

/**
 * @brief Función que valida un nivel de pipeleak en texto (archivo o estándar).
 * @param file_name Dirección al archivo de entrada.
 * @param file_output Dirección al archivo de salida.
 * @param ob Booleano que indica si la salida es binaria o no.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int validate_level_text(const char* file_name, const char* file_output,
  const bool ob, level_t* level);

/**
 * @brief Función que valida un nivel de pipeleak en un archivo binario.
 * @param file_name Dirección al archivo de entrada.
 * @param file_output Dirección al archivo de salida.
 * @param ob Booleano que indica si la salida es binaria o no.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int validate_level_binary_file(const char* file_name, const char* file_output,
  const bool ob, level_t* level);

/**
 * @brief Función que valida un nivel de pipeleak en la entrada estándar binaria.
 * @param file_output Dirección al archivo de salida.
 * @param ob Booleano que indica si la salida es binaria o no.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @return Número que representa la ejecución fallida (1) o exitosa (0) de la función.
 */
int validate_level_binary_standard(const char* file_output, const bool ob,
  level_t* level);

#endif
