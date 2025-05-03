// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "common.h"

// Función para convertir un nivel a salida textual.
int convert_to_text(const char* file_name, const char* file_output,
  const bool ib, level_t* level) {
  int error = EXIT_SUCCESS;

  // Lectura de la entrada.
  if (ib == false) {
    error = create_level_txt(file_name, level);
    if (error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to load level.\n");
      return error;
    }
  } else if (file_name == NULL && ib == true) {
    error = create_level_bin_standard(level);
    if (error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to load level.\n");
      return error;
    }
  } else if (file_name != NULL && ib == true) {
    error = create_level_bin_file(file_name, level);
    if (error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to load level.\n");
      return error;
    }
  }

  // Archivo de salida.
  FILE* file = (file_output != NULL) ? fopen(file_output, "w"): stdout;

  // Salida de los valores iniciales.
  fprintf(file, "%u %u %u %u\n\n", level->rows, level->cols,
    level->hydrants_amount, level->drains_amount);

  // Salida de los hidrantes.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    fprintf(file, "%u %u %c\n", level->hydrants[i].row_position,
      level->hydrants[i].col_position, level->hydrants[i].facing);
  }

  // Salida de los drejanes.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    fprintf(file, "%u %u %c\n", level->drains[i].row_position,
      level->drains[i].col_position, level->drains[i].facing);
  }

  fprintf(file, "\n");

  // Salida de la matriz.
  for (uint32_t i = 0; i < level->rows; ++i) {
    for (uint32_t j = 0; j < level->cols; ++j) {
      (j != level->cols - 1)
      ? fprintf(file, "%X ", level->map[i][j].id)
      : fprintf(file, "%X\n", level->map[i][j].id);
    }
  }

  // Liberación de memoria.
  fclose(file);
  free(level->hydrants);
  free(level->drains);
  destroy_pipe_matrix(level->map, level->rows);
  return error;
}

// Función para convertir un nivel a salida en archivo binario.
int convert_to_binary_file(const char* file_name, const char* file_output,
  const bool ib, level_t* level) {
    int error = EXIT_SUCCESS;

    // Lectura de la entrada.
    if (ib == false) {
      error = create_level_txt(file_name, level);
      if (error == EXIT_FAILURE) {
        fprintf(stderr, "error: failed to load level.\n");
        return error;
      }
    } else if (file_name == NULL && ib == true) {
      error = create_level_bin_standard(level);
      if (error == EXIT_FAILURE) {
        fprintf(stderr, "error: failed to load level.\n");
        return error;
      }
    } else if (file_name != NULL && ib == true) {
      error = create_level_bin_file(file_name, level);
      if (error == EXIT_FAILURE) {
        fprintf(stderr, "error: failed to load level.\n");
        return error;
      }
    }

    FILE* file = fopen(file_output, "wb");

    // Salida de los valores iniciales.
    fwrite(&level->rows, sizeof(uint32_t), 1, file);
    fwrite(&level->cols, sizeof(uint32_t), 1, file);
    fwrite(&level->hydrants_amount, sizeof(uint32_t), 1, file);
    fwrite(&level->drains_amount, sizeof(uint32_t), 1, file);

    // Salida de los hidrantes
    for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
      fwrite(&level->hydrants[i].row_position, sizeof(uint32_t), 1, file);
      fwrite(&level->hydrants[i].col_position, sizeof(uint32_t), 1, file);
      fwrite(&level->hydrants[i].facing, sizeof(char), 1, file);
    }

    // Salida de los drenajes
    for (uint32_t i = 0; i < level->drains_amount; ++i) {
      fwrite(&level->drains[i].row_position, sizeof(uint32_t), 1, file);
      fwrite(&level->drains[i].col_position, sizeof(uint32_t), 1, file);
      fwrite(&level->drains[i].facing, sizeof(char), 1, file);
    }

    // Array con el id de cada pipe.
    uint32_t counter = 0;
    uint32_t cell_amount = level->rows * level->cols;
    uint8_t* id_values = (uint8_t*)calloc(cell_amount, sizeof(uint8_t));
    if (id_values == NULL) {
      fprintf(stderr, "error: failed to allocate memory.\n");
      error = EXIT_FAILURE;
      return error;
    }
    for (uint32_t i = 0; i < level->rows; ++i) {
      for (uint32_t j = 0; j < level->cols; ++j) {
        id_values[counter] = (uint8_t)level->map[i][j].id;
        counter++;
      }
    }

    // Salida de bytes con cada pipe.
    uint32_t index_counter = 0;
    while (index_counter < cell_amount) {
      if (index_counter + 1 < cell_amount) {
        uint8_t compact_value = id_values[index_counter] << 4;
        compact_value = compact_value | id_values[index_counter + 1];
        fwrite(&compact_value, sizeof(uint8_t), 1, file);

      } else {
        uint8_t compact_value = id_values[index_counter] << 4;
        fwrite(&compact_value, sizeof(uint8_t), 1, file);
      }
      index_counter = index_counter + 2;
    }

    // Liberación de memoria.
    fclose(file);
    free(id_values);
    free(level->hydrants);
    free(level->drains);
    destroy_pipe_matrix(level->map, level->rows);
    return error;
  }

// Función para convertir un nivel a salida estándar binaria.
int convert_to_binary_standard(const char* file_name, const bool ib,
  level_t* level) {
  int error = EXIT_SUCCESS;

  // Lectura de la entrada.
  if (ib == false) {
    error = create_level_txt(file_name, level);
    if (error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to load level.\n");
      return error;
    }
  } else if (file_name == NULL && ib == true) {
    error = create_level_bin_standard(level);
    if (error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to load level.\n");
      return error;
    }
  } else if (file_name != NULL && ib == true) {
    error = create_level_bin_file(file_name, level);
    if (error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to load level.\n");
      return error;
    }
  }

  // Salida de los valores iniciales
  print_hex_le(level->rows, NULL);
  print_hex_le(level->cols, NULL);
  print_hex_le(level->hydrants_amount, NULL);
  print_hex_le(level->drains_amount, NULL);
  fprintf(stdout, "\n");

  int bytes_printed = 0;

  // Salida de los hidrantes.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    print_hex_le(level->hydrants[i].row_position, &bytes_printed);
    print_hex_le(level->hydrants[i].col_position, &bytes_printed);
    if (bytes_printed == 16) {
      fprintf(stdout, "\n");
      bytes_printed = 0;
    }
    fprintf(stdout, "%02X ", (unsigned char)level->hydrants[i].facing);
    bytes_printed++;
  }

  // Salida de los drenajes.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    print_hex_le(level->drains[i].row_position, &bytes_printed);
    print_hex_le(level->drains[i].col_position, &bytes_printed);
    if (bytes_printed == 16) {
      fprintf(stdout, "\n");
      bytes_printed = 0;
    }
    fprintf(stdout, "%02X ", (unsigned char)level->drains[i].facing);
    bytes_printed++;
  }

  // Array con el id de cada pipe.
  uint32_t counter = 0;
  uint32_t cell_amount = level->rows * level->cols;
  uint8_t* id_values = (uint8_t*)calloc(cell_amount, sizeof(uint8_t));
  if (id_values == NULL) {
    fprintf(stderr, "error: failed to allocate memory.\n");
    error = EXIT_FAILURE;
    return error;
  }
  for (uint32_t i = 0; i < level->rows; ++i) {
    for (uint32_t j = 0; j < level->cols; ++j) {
      id_values[counter] = (uint8_t)level->map[i][j].id;
      counter++;
    }
  }

  // Salida de bytes con cada pipe.
  uint32_t index = 0;
  while (index < cell_amount) {
    uint8_t byte = 0;
    if (index + 1 < cell_amount) {
      byte = byte | (id_values[index] << 4);
      byte = byte | id_values[index + 1];
    } else {
      byte = byte | (id_values[index] << 4);
    }
    if (bytes_printed == 16) {
      fprintf(stdout, "\n");
      bytes_printed = 0;
    }
    fprintf(stdout, "%02X ", byte);
    bytes_printed++;
    index += 2;
  }

  // Verifica si antes no se ha hecho un salto de línea.
  if (bytes_printed != 0) {
    fprintf(stdout, "\n");
  }

  // Liberación de memoria.
  free(id_values);
  free(level->hydrants);
  free(level->drains);
  destroy_pipe_matrix(level->map, level->rows);
  return error;
}
