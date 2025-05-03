// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0

/**
 * @file validate.c
 * @brief Módulo con funciones para validar un nivel de pipeleak.
 * @author Josías Orozco
 * @version 1.0
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#include "validate.h"
#include "common.h"

/**
 * @brief Verifica el estado de un nivel de PipeLeak y determina si está resuelto o presenta fugas.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @param file_output Dirección al archivo de salida.
 * @param ob Booleano que indica si la salida es binaria o no.
 */
void flow_analyzer(level_t* level, const char* file_output, const bool ob);

/**
 * @brief Auxiliar para verificar fugas en los hidrantes del nivel.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @param row Fila a verificar.
 * @param col Columna a verificar.
 * @param leak Referencia a una variable que determina si hubo fuga.
 * @param direction Apertura a verificar.
 * @param ob Booleano que indica si la salida es binaria o no.
 * @param file_output Dirección al archivo de salida.
 */
void hydrant_leak_check(level_t* level, const uint32_t row, const uint32_t col,
  bool* leak, const char direction, const bool ob, const char* file_output);

/**
 * @brief Auxiliar para verificar fugas en los drenajes del nivel.
 * @param level Referencia al struct de un nivel de pipeleak.
 * @param row Fila a verificar.
 * @param col Columna a verificar.
 * @param leak Referencia a una variable que determina si hubo fuga.
 * @param direction Apertura a verificar.
 * @param ob Booleano que indica si la salida es binaria o no.
 * @param file_output Dirección al archivo de salida.
 */
void drain_leak_check(level_t* level, const uint32_t row, const uint32_t col,
  bool* leak, const char direction, const bool ob, const char* file_output);

/**
 * @brief Subrutina que reporta una fugar en la salida indicada.
 * @param row Fila de la fuga.
 * @param col Columna de la fuga.
 * @param direction Dirección de la fuga.
 * @param file_output Dirección al archivo de salida.
 * @param ob Booleano que indica si la salida es binaria o no.
 */
void leak_reporter(const uint32_t row, const uint32_t col, const char direction,
  const char* file_output, const bool ob);

// Función para validar un nivel con entrada textual.
int validate_level_text(const char* file_name, const char* file_output,
  const bool ob, level_t* level) {
  int error = EXIT_SUCCESS;

  // Lectura del nivel a analizar.
  error = create_level_txt(file_name, level);
  if (error == EXIT_FAILURE) {
    fprintf(stderr, "error: failed to load level.\n");
    return error;
  }

  // Validación del nivel.
  flow_analyzer(level, file_output, ob);

  // Liberación de memoria.
  free(level->hydrants);
  free(level->drains);
  destroy_pipe_matrix(level->map, level->rows);
  return error;
}

// Función para validar un nivel con entrada binaria desde un archivo.
int validate_level_binary_file(const char* file_name, const char* file_output,
  const bool ob, level_t* level) {
  int error = EXIT_SUCCESS;

  // Lectura del nivel a analizar.
  error = create_level_bin_file(file_name, level);
  if (error == EXIT_FAILURE) {
    fprintf(stderr, "error: failed to load level\n");
    return error;
  }

  // Validación del nivel.
  flow_analyzer(level, file_output, ob);

  // Liberación de memoria.
  free(level->hydrants);
  free(level->drains);
  destroy_pipe_matrix(level->map, level->rows);
  return error;
}

// Función para validar un nivel con entrada binaria estándar (hex).
int validate_level_binary_standard(const char* file_output, const bool ob,
  level_t* level) {
  int error = EXIT_SUCCESS;

  // Lectura del nivel a analizar.
  error = create_level_bin_standard(level);
  if (error == EXIT_FAILURE) {
    fprintf(stderr, "error: failed to load level\n");
    return error;
  }

  // Validación del nivel.
  flow_analyzer(level, file_output, ob);

  // Liberación de memoria.
  free(level->hydrants);
  free(level->drains);
  destroy_pipe_matrix(level->map, level->rows);
  return error;
}

// Función para analizar un nivel.
void flow_analyzer(level_t* level, const char* file_output, const bool ob) {
  bool leak = false;
  // Análisis de cada pipe.
  for (uint32_t i = 0; i < level->rows; ++i) {
    for (uint32_t j = 0; j < level->cols; ++j) {
      if (level->map[i][j].openings[0]) {
        if (i == 0) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hidrante.
          for (uint32_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == NORTH) {
                dead_end = false;
                break;
              } else {
                if (file_output == NULL) {
                  leak_reporter(i + 1, j + 1, NORTH, file_output, ob);
                  found = true;
                  leak = true;
                  break;
                }
              }
            }
          }
          if (dead_end && !found) {
            // Verifica si conecta con un drenaje.
            for (uint32_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == NORTH) {
                  dead_end = false;
                  break;
                } else {
                  if (file_output == NULL) {
                    leak_reporter(i + 1, j + 1, NORTH, file_output, ob);
                    found = true;
                    leak = true;
                    break;
                  }
                }
              }
            }
          }
          if (dead_end && !found) {
            leak_reporter(i + 1, j + 1, NORTH, file_output, ob);
            leak = true;
          }
        } else if (!level->map[i - 1][j].openings[2]) {
          leak_reporter(i + 1, j + 1, NORTH, file_output, ob);
          leak = true;
        }
      } else {
          // Verifica si el hydrante o el drenaje tiene leaks.
          hydrant_leak_check(level, i, j, &leak, NORTH, ob, file_output);
          drain_leak_check(level, i, j, &leak, NORTH, ob, file_output);
      }
      if (level->map[i][j].openings[1]) {
        if (j + 1 >= level->cols) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hidrante.
          for (uint32_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == EAST) {
                dead_end = false;
                break;
              } else {
                if (file_output == NULL) {
                  leak_reporter(i + 1, j + 1, EAST, file_output, ob);
                  found = true;
                  leak = true;
                  break;
                }
              }
            }
          }
          if (dead_end && !found) {
            // Verifica si conecta con un drenaje.
            for (uint32_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == EAST) {
                  dead_end = false;
                  break;
                } else {
                  if (file_output == NULL) {
                    leak_reporter(i + 1, j + 1, EAST, file_output, ob);
                    found = true;
                    leak = true;
                    break;
                  }
                }
              }
            }
          }
          if (dead_end && !found) {
            leak_reporter(i + 1, j + 1, EAST, file_output, ob);
            leak = true;
          }
        } else if (!level->map[i][j + 1].openings[3]) {
          leak_reporter(i + 1, j + 1, EAST, file_output, ob);
          leak = true;
        }
      } else {
        // Verifica si el hidrante o el drain tiene leaks.
        hydrant_leak_check(level, i, j, &leak, EAST, ob, file_output);
        drain_leak_check(level, i, j, &leak, EAST, ob, file_output);
      }
      if (level->map[i][j].openings[2]) {
        if (i + 1 >= level->rows) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hidrante
          for (uint32_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == SOUTH) {
                dead_end = false;
                break;
              } else {
                if (file_output == NULL) {
                  leak_reporter(i + 1, j + 1, SOUTH, file_output, ob);
                  found = true;
                  leak = true;
                  break;
                }
              }
            }
          }
          if (dead_end && !found) {
            // Verifica si conecta con un drenaje.
            for (uint32_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == SOUTH) {
                  dead_end = false;
                  break;
                } else {
                  if (file_output == NULL) {
                    leak_reporter(i + 1, j + 1, SOUTH, file_output, ob);
                    found = true;
                    leak = true;
                    break;
                  }
                }
              }
            }
          }
          if (dead_end && !found) {
            leak_reporter(i + 1, j + 1, SOUTH, file_output, ob);
            leak = true;
          }
        } else if (!level->map[i + 1][j].openings[0]) {
          leak_reporter(i + 1, j + 1, SOUTH, file_output, ob);
          leak = true;
        }
      } else {
        // Verifica si el hidrante o el drain tiene leaks.
        hydrant_leak_check(level, i, j, &leak, SOUTH, ob, file_output);
        drain_leak_check(level, i, j, &leak, SOUTH, ob, file_output);
      }
      if (level->map[i][j].openings[3]) {
        if (j == 0) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hydrant
          for (uint32_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == WEST) {
                dead_end = false;
                break;
              } else {
                if (file_output == NULL) {
                  leak_reporter(i + 1, j + 1, WEST, file_output, ob);
                  found = true;
                  leak = true;
                  break;
                }
              }
            }
          }
          if (dead_end && !found) {
            // Verifica si conecta con un drenaje.
            for (uint32_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == WEST) {
                  dead_end = false;
                  break;
                } else {
                  if (file_output == NULL) {
                    leak_reporter(i + 1, j + 1, WEST, file_output, ob);
                    found = true;
                    leak = true;
                    break;
                  }
                }
              }
            }
          }
          if (dead_end && !found) {
            leak_reporter(i + 1, j + 1, WEST, file_output, ob);
            leak = true;
          }
        } else if (!level->map[i][j - 1].openings[1]) {
          leak_reporter(i + 1, j + 1, WEST, file_output, ob);
          leak = true;
        }
      } else {
        // Verifica si el hidrante o el drenaje tiene leaks.
        hydrant_leak_check(level, i, j, &leak, WEST, ob, file_output);
        drain_leak_check(level, i, j, &leak, WEST, ob, file_output);
      }
    }
  }


  // Reporte en caso de solución
  if (leak == false) {
    if (!ob) {
      if (file_output == NULL) {
        fprintf(stdout, "solved\n");
      } else {
        FILE* output = fopen(file_output, "w");
        fprintf(output, "solved\n");
        fclose(output);
      }
    }
  }
}

// Función para verificar leaks en hidrantes.
void hydrant_leak_check(level_t* level, const uint32_t row, const uint32_t col,
  bool* leak, const char direction, const bool ob, const char* file_output) {
  // Verifica si existe algún leak
  for (uint32_t s = 0; s < level->hydrants_amount; ++s) {
    if (level->hydrants[s].row_position - 1 == row
      && level->hydrants[s].col_position - 1 == col) {
      if (level->hydrants[s].facing == direction) {
        leak_reporter(row + 1, col + 1, direction, file_output, ob);
        *leak = true;
        break;
      }
    }
  }
}

// Función para verificar leaks en drenajes.
void drain_leak_check(level_t* level, const uint32_t row, const uint32_t col,
  bool* leak, const char direction, const bool ob, const char* file_output) {
  // Verifica si existe algún leak.
  for (uint32_t d = 0; d < level->drains_amount; ++d) {
    if (level->drains[d].row_position - 1 == row
      && level->drains[d].col_position - 1 == col) {
      if (level->drains[d].facing == direction) {
        leak_reporter(row + 1, col + 1, direction, file_output, ob);
        *leak = true;
        break;
      }
    }
  }
}

// Función para reportar leaks dependiendo de la salida.
void leak_reporter(const uint32_t row, const uint32_t col, const char direction,
  const char* file_output, const bool ob) {
  if (file_output == NULL && ob == false) {  // Salida estándar textual.
    fprintf(stdout, "leak %u %u %c\n", row, col, direction);

  } else if (file_output != NULL && ob == false) {  // Salida en archivo txt.
    FILE* output = fopen(file_output, "a");
    fprintf(output, "leak %u %u %c\n", row, col, direction);
    fclose(output);

  } else if (file_output != NULL && ob == true) {  // Salida en archivo binario.
    uint32_t row_out = row;
    uint32_t col_out = col;
    char dir_out = direction;

    FILE* output = fopen(file_output, "ab");
    fwrite(&row_out, sizeof(uint32_t), 1, output);
    fwrite(&col_out, sizeof(uint32_t), 1, output);
    fwrite(&dir_out, sizeof(char), 1, output);

  } else if (file_output == NULL && ob == true) {  // Salida estándar binaria.
    print_hex_le(row, NULL);
    print_hex_le(col, NULL);
    fprintf(stdout, "%02X\n", (unsigned char)direction);
  }
}
