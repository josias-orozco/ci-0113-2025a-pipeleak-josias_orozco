// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>

#include "common.h"

// Funcion para crear un nivel a partir de texto.
int create_level_txt(const char* file_name, level_t* level) {
  int error = EXIT_SUCCESS;

  // Lectura del archivo.
  FILE* file = (file_name != NULL) ? fopen(file_name, "r"): stdin;

  if (file_name == NULL) {
    printf("**Standard Text Level Reading**\n");
    printf("Level data format:\n\n");

    printf("[Initial data]: rows columns hydrants_amount drains_amount\n");
    printf("(empty line)\n");
    printf("[Hydrant (one per line)]: row column facing\n");
    printf("[Drain (one per line)]: row column facing\n");
    printf("(Empty line)\n");
    printf("[Pipe matrix]:\n");
    printf("[Each cell represented by one hex character (0-F)]\n");
    printf("[Follow the structure: rows x cols]\n\n");
  }

  // Lectura de datos iniciales del nivel.
  if (fscanf(file, "%u %u %u %u\n", &level->rows, &level->cols,
    &level->hydrants_amount, &level->drains_amount) != 4)  {
    fprintf(stderr, "error: invalid data.\n");

    if (file_name != NULL) {
      fclose(file);
    }

    return EXIT_FAILURE;  // Evita la creación del nivel.
  }


  // Designación de memoria para las estructuras de datos.
  level->map = create_pipe_matrix(level->rows, level->cols);
  level->hydrants = (hydrant_t*)calloc(level->hydrants_amount,
    sizeof(hydrant_t));
  level->drains = (drain_t*)calloc(level->drains_amount, sizeof(drain_t));

  // Almacena la informacion de los hidrantes.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    // Auxiliar para almacenar los hidrantes.
    hydrant_t hydrant_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };
    char direction;

    if (fscanf(file, "%u %u %c\n", &hydrant_aux.row_position,
      &hydrant_aux.col_position, &direction) != 3) {
      fprintf(stderr, "error: invalid hydrant format %u.\n", i + 1);
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }

    if (hydrant_aux.row_position == 1 ||
      hydrant_aux.row_position == level->rows ||
      hydrant_aux.col_position == 1 ||
      hydrant_aux.col_position == level->cols) {
      switch (direction) {
        case 'N': hydrant_aux.facing = 'N'; break;
        case 'S': hydrant_aux.facing = 'S'; break;
        case 'E': hydrant_aux.facing = 'E'; break;
        case 'W': hydrant_aux.facing = 'W'; break;
        default:
          fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
          return EXIT_FAILURE;
      }
      level->hydrants[i] = hydrant_aux;
    } else {
      fprintf(stderr, "error: invalid hydrant (%u, %u)\n",
        hydrant_aux.row_position, hydrant_aux.col_position);
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Verifica que no falten hidrantes por asignar.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    if (level->hydrants[i].row_position == 0
      && level->hydrants[i].col_position == 0
      && level->hydrants[i].facing == '\0') {
      fprintf(stderr, "error: not enough hydrant data.\n");
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Almacena la informacion de los drenajes.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    // Auxiliar para almacenar los drenajes.
    drain_t drain_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };
    char direction;

    if (fscanf(file, "%u %u %c\n", &drain_aux.row_position,
      &drain_aux.col_position, &direction) != 3) {
      fprintf(stderr, "error: invalid drain format. %u.\n", i + 1);
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }
    if (drain_aux.row_position == 1 ||
      drain_aux.row_position == level->rows ||
      drain_aux.col_position == 1 ||
      drain_aux.col_position == level->cols) {
      switch (direction) {
        case 'N': drain_aux.facing = 'N'; break;
        case 'S': drain_aux.facing = 'S'; break;
        case 'E': drain_aux.facing = 'E'; break;
        case 'W': drain_aux.facing = 'W'; break;
        default:
          fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
          return EXIT_FAILURE;
      }
      level->drains[i] = drain_aux;
    } else {
      fprintf(stderr, "error: invalid drain (%u, %u)\n",
        drain_aux.row_position, drain_aux.col_position);
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Verifica que no falten drenajes por asignar.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    if (level->drains[i].row_position == 0
      && level->drains[i].col_position == 0
      && level->drains[i].facing == '\0') {
      fprintf(stderr, "error: not enough drain data.\n");
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Lectura de la matriz.
  for (uint32_t i = 0; i < level->rows; ++i) {
    for (uint32_t j = 0; j < level->cols; ++j) {
      uint32_t id_aux;
      if (fscanf(file, "%x", &id_aux) != 1 || id_aux > 15) {
        fprintf(stderr, "error: invalid matrix format.\n");
        if (file_name != NULL) fclose(file);
        return EXIT_FAILURE;
      }
      level->map[i][j] = id_to_pipe(id_aux);
    }
  }

  fclose(file);
  return error;
}

// Función para crear un nivel a partir de un archivo binario.
int create_level_bin_file(const char* file_name, level_t* level) {
  int error = EXIT_SUCCESS;
  FILE* file = fopen(file_name, "rb");

  // Lectura de valores iniciales.
  if (fread(&level->rows, sizeof(uint32_t), 1, file) != 1 ||
    fread(&level->cols, sizeof(uint32_t), 1, file) != 1 ||
    fread(&level->hydrants_amount, sizeof(uint32_t), 1, file) != 1 ||
    fread(&level->drains_amount, sizeof(uint32_t), 1, file) != 1) {
    fprintf(stderr, "error: failed to read level initial data.\n");
    fclose(file);
    error = EXIT_FAILURE;
    return error;
  }

  // Designacion de memoria para las estructuras de datos.
  level->map = create_pipe_matrix(level->rows, level->cols);
  level->hydrants = (hydrant_t*)calloc(level->hydrants_amount,
    sizeof(hydrant_t));
  level->drains = (drain_t*)calloc(level->drains_amount, sizeof(drain_t));

  // Almacena la información de los hidrantes.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    // Auxiliar para almacenar los hidrantes..
    hydrant_t hydrant_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };
    char direction;

    if (fread(&hydrant_aux.row_position, sizeof(uint32_t), 1, file) != 1 ||
      fread(&hydrant_aux.col_position, sizeof(uint32_t), 1, file) != 1 ||
      fread(&direction, sizeof(uint8_t), 1, file) != 1) {
      fprintf(stderr, "error: failed to read hydrant [%u] data.\n", i + 1);

      fclose(file);
      return EXIT_FAILURE;
    }

    if (hydrant_aux.row_position == 1 ||
      hydrant_aux.row_position == level->rows ||
      hydrant_aux.col_position == 1 ||
      hydrant_aux.col_position == level->cols) {
      switch (direction) {
        case 'N': hydrant_aux.facing = 'N'; break;
        case 'S': hydrant_aux.facing = 'S'; break;
        case 'E': hydrant_aux.facing = 'E'; break;
        case 'W': hydrant_aux.facing = 'W'; break;
        default:
          fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
          return EXIT_FAILURE;
      }
      level->hydrants[i] = hydrant_aux;
    } else {
      fprintf(stderr, "error: invalid hydrant (%u, %u)\n",
        hydrant_aux.row_position, hydrant_aux.col_position);
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Verifica que no falten hidrantes por asignar.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    if (level->hydrants[i].row_position == 0
      && level->hydrants[i].col_position == 0
      && level->hydrants[i].facing == '\0') {
      fprintf(stderr, "error: not enough hydrant data.\n");
      fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Almacena la información de los drenajes.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    // Auxiliar para almacenar los drenajes.
    drain_t drain_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };
    char direction;

    if (fread(&drain_aux.row_position, sizeof(uint32_t), 1, file) != 1 ||
      fread(&drain_aux.col_position, sizeof(uint32_t), 1, file) != 1 ||
      fread(&direction, sizeof(uint8_t), 1, file) != 1) {
      fprintf(stderr, "error: failed to read drain [%u] data.\n", i + 1);

      fclose(file);
      return EXIT_FAILURE;
    }

    if (drain_aux.row_position == 1 ||
      drain_aux.row_position == level->rows ||
      drain_aux.col_position == 1 ||
      drain_aux.col_position == level->cols) {
      switch (direction) {
        case 'N': drain_aux.facing = 'N'; break;
        case 'S': drain_aux.facing = 'S'; break;
        case 'E': drain_aux.facing = 'E'; break;
        case 'W': drain_aux.facing = 'W'; break;
        default:
          fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
          return EXIT_FAILURE;
      }
      level->drains[i] = drain_aux;
    } else {
      fprintf(stderr, "error: invalid drain (%u, %u)\n",
        drain_aux.row_position, drain_aux.col_position);
      if (file_name != NULL) fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Verifica que no falten drenajes por asignar.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    if (level->drains[i].row_position == 0
      && level->drains[i].col_position == 0
      && level->drains[i].facing == '\0') {
      fprintf(stderr, "error: not enough drain data.\n");
      fclose(file);
      return EXIT_FAILURE;
    }
  }

  // Lectura de la matriz.
  uint32_t cell_amount = level->rows * level->cols;
  uint32_t bytes_needed = (cell_amount + 1) / 2;

  // Array para almacenar cada byte.
  uint8_t* buffer = (uint8_t*)calloc(bytes_needed, sizeof(uint8_t));
  if (buffer == NULL) {
    fprintf(stderr, "error: matrix buffer memory allocation failed.");
    error = EXIT_FAILURE;
    fclose(file);
    return error;
  }

  // Leer los bytes de la matriz.
  if (fread(buffer, sizeof(uint8_t), bytes_needed, file) != bytes_needed) {
    fprintf(stderr, "error: invalid matrix format.\n");
    free(buffer);
    fclose(file);
    return EXIT_FAILURE;
  }

  // Recorre cada byte del array.
  uint32_t buffer_index = 0;
  for (uint32_t i = 0; i < level->rows; ++i) {
    for (uint32_t j = 0; j < level->cols; ++j) {
      uint32_t byte = buffer[buffer_index / 2];
      uint32_t nibble;

      // Determina el nibble del byte.
      if (buffer_index % 2 == 0) {
        nibble = (byte >> 4) & 0x0F;  // Parte alta del byte
      } else {
        nibble = byte & 0x0F;  // Parte baja del byte
      }

      level->map[i][j] = id_to_pipe(nibble);
      ++buffer_index;
    }
  }
  free(buffer);
  fclose(file);
  return error;
}

// Función para crear un nivel a partir de la entrada estandar binaria.
int create_level_bin_standard(level_t* level) {
  int error = EXIT_SUCCESS;

  printf("**Standard Binary Level Reading**\n");
  printf("Level data format:\n\n");

  printf("- Each line must contain exactly 16 bytes (formatted as 'xx'),"
    " unless the file ends earlier.\n");
  printf("- All numbers are stored in little-endian format.\n\n");

  printf("Initial data:\n");
  printf("[4B 4B 4B 4B] => rows, cols, hydrants_amount, drains_amount\n\n");

  printf("Hydrant data (for each hydrant):\n");
  printf("[4B 4B 1B] => row, column, direction (ASCII value)\n\n");

  printf("Drain data (for each drain):\n");
  printf("[4B 4B 1B] => row, column, direction (ASCII value)\n\n");

  printf("Matrix data (for each cell):\n");
  printf("Each byte contains two matrix cells, packed as two 4-bit values"
    " (values 0-F).\n");
  printf("High nibble: first cell; Low nibble: second cell.\n\n");

  // Lectura de valores iniciales.
  level->rows = read_hex_unsigned_int32(&error);
  level->cols = read_hex_unsigned_int32(&error);
  level->hydrants_amount = read_hex_unsigned_int32(&error);
  level->drains_amount = read_hex_unsigned_int32(&error);

  if (error == EXIT_FAILURE) {
    fprintf(stderr, "error: invalid data.\n");
    return EXIT_FAILURE;
  }

  // Designación de memoria para las estructuras de datos.
  level->map = create_pipe_matrix(level->rows, level->cols);
  level->hydrants = (hydrant_t*)calloc(level->hydrants_amount,
    sizeof(hydrant_t));
  level->drains = (drain_t*)calloc(level->drains_amount, sizeof(drain_t));


  // Almacena la información de los hidrantes.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    // Auxiliar para almacenar los hidrantes.
    hydrant_t hydrant_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };
    char direction;

    // Lectura de cada hidrante.
    hydrant_aux.row_position = read_hex_unsigned_int32(&error);
    hydrant_aux.col_position = read_hex_unsigned_int32(&error);
    if (fscanf(stdin, "%2hhx", (unsigned char*)&direction) != 1
      || error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to read hydrant [%u] data.\n", i + 1);
      return EXIT_FAILURE;
    }

    if (hydrant_aux.row_position == 1 ||
      hydrant_aux.row_position == level->rows ||
      hydrant_aux.col_position == 1 ||
      hydrant_aux.col_position == level->cols) {
      switch (direction) {
        case 'N': hydrant_aux.facing = 'N'; break;
        case 'S': hydrant_aux.facing = 'S'; break;
        case 'E': hydrant_aux.facing = 'E'; break;
        case 'W': hydrant_aux.facing = 'W'; break;
        default:
          fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
          return EXIT_FAILURE;
      }
      level->hydrants[i] = hydrant_aux;
    } else {
      fprintf(stderr, "error: invalid hydrant (%u, %u)\n",
        hydrant_aux.row_position, hydrant_aux.col_position);
      return EXIT_FAILURE;
    }
  }

  // Verifica que no falten hidrantes por asignar.
  for (uint32_t i = 0; i < level->hydrants_amount; ++i) {
    if (level->hydrants[i].row_position == 0
      && level->hydrants[i].col_position == 0
      && level->hydrants[i].facing == '\0') {
      fprintf(stderr, "error: not enough hydrant data.\n");
      return EXIT_FAILURE;
    }
  }

  // Almacena la información de los drenajes.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    // Auxiliar para almacenar los drenajes.
    drain_t drain_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };
    char direction;

    // Lectura de cada drenaje.
    drain_aux.row_position = read_hex_unsigned_int32(&error);
    drain_aux.col_position = read_hex_unsigned_int32(&error);
    if (fscanf(stdin, "%2hhx", (unsigned char*)&direction) != 1
      || error == EXIT_FAILURE) {
      fprintf(stderr, "error: failed to read drain [%u] data.\n", i + 1);
      return EXIT_FAILURE;
    }

    if (drain_aux.row_position == 1 ||
      drain_aux.row_position == level->rows ||
      drain_aux.col_position == 1 ||
      drain_aux.col_position == level->cols) {
      switch (direction) {
        case 'N': drain_aux.facing = 'N'; break;
        case 'S': drain_aux.facing = 'S'; break;
        case 'E': drain_aux.facing = 'E'; break;
        case 'W': drain_aux.facing = 'W'; break;
        default:
          fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
          return EXIT_FAILURE;
      }
      level->drains[i] = drain_aux;
    } else {
      fprintf(stderr, "error: invalid drain (%u, %u)\n",
        drain_aux.row_position, drain_aux.col_position);
      return EXIT_FAILURE;
    }
  }

  // Verifica que no falten drenajes por asignar.
  for (uint32_t i = 0; i < level->drains_amount; ++i) {
    if (level->drains[i].row_position == 0
      && level->drains[i].col_position == 0
      && level->drains[i].facing == '\0') {
      fprintf(stderr, "error: not enough drain data.\n");
      return EXIT_FAILURE;
    }
  }

  // Lectura de la matriz.

  // Array para almacenar los datos de la matriz.
  uint32_t cell_amount = level->rows * level->cols;
  uint32_t bytes_needed = (cell_amount + 1) / 2;
  uint8_t* buffer = (uint8_t*)calloc(bytes_needed, sizeof(uint8_t));
  if (!buffer) {
    fprintf(stderr, "error: memory allocation failed.\n");
    return EXIT_FAILURE;
  }

  // Lee cada dato de la matriz (xx) y lo guarda como un byte.
  for (uint32_t i = 0; i < bytes_needed; ++i) {
    if (fscanf(stdin, "%2hhx", &buffer[i]) != 1) {
      fprintf(stderr, "error: invalid matrix format.\n");
      free(buffer);
      return EXIT_FAILURE;
    }
  }

  // Recorre cada celda y obtiene el nibble correspondiente.
  uint32_t buffer_index = 0;
  for (uint32_t i = 0; i < level->rows; ++i) {
    for (uint32_t j = 0; j < level->cols; ++j) {
      uint8_t byte = buffer[buffer_index / 2];
      uint8_t nibble = (buffer_index % 2 == 0)
        ? (byte >> 4) & 0x0F  // nibble alto
        : byte & 0x0F;        // nibble bajo

      level->map[i][j] = id_to_pipe(nibble);
      ++buffer_index;
    }
  }

  free(buffer);
  return error;
}

// Función para crear una matriz.
pipe_t** create_pipe_matrix(const uint32_t rows, const uint32_t cols) {
  pipe_t** matrix = (pipe_t**)calloc(rows, sizeof(pipe_t*));
  if (matrix != NULL) {
    for (size_t i = 0; i < rows; ++i) {
      matrix[i] = (pipe_t*)calloc(cols, sizeof(pipe_t));
      if (matrix[i] == NULL) {
        // Liberación de memoria.
        destroy_pipe_matrix(matrix, i - 1);
        matrix = NULL;
        break;
      }
    }
  }
  return matrix;
}

// Función para liberar la memoria asignada a una matriz.
void destroy_pipe_matrix(pipe_t** matrix, const uint32_t rows) {
  for (size_t i = 0; i < rows; ++i) {
    free(matrix[i]);
  }
  free(matrix);
}

// Función para convertir un id a una pipe.
pipe_t id_to_pipe(const uint32_t pipe_id) {
  pipe_t pipe = {
    .id = pipe_id,
  };
  pipe.openings[0] = (pipe.id & 0x08) != 0;  // NORTH
  pipe.openings[1] = (pipe.id & 0x04) != 0;  // EAST
  pipe.openings[2] = (pipe.id & 0x02) != 0;  // SOUTH
  pipe.openings[3] = (pipe.id & 0x01) != 0;  // WEST

  return pipe;
}

// Función para imprimir números de 4 bytes en hex little endian.
void print_hex_le(const uint32_t number, int* counter) {
  // Convierte el puntero a un número en un array de bytes.
  uint8_t* bytes = (uint8_t*)&number;

  if (counter == NULL) {
    // Imprime el array byte por byte en hex.
    for (int i = 0; i < 4; i++) {
      fprintf(stdout, "%02X ", bytes[i]);
    }
  } else {
    // Imprime el array byte por byte en hex.
    for (int i = 0; i < 4; i++) {
      if (*counter == 16) {
        fprintf(stdout, "\n");
        *counter = 0;
      }
      fprintf(stdout, "%02X ", bytes[i]);
      (*counter)++;
    }
  }
}

// Función para leer números de 4 bytes en hex little endian.
uint32_t read_hex_unsigned_int32(int* error) {
  uint8_t buffer[4];
  uint32_t value = 0;

  // Lectura del número byte por byte.
  int counter = 0;
  while (counter < 4) {
    if (fscanf(stdin, "%2hhx", &buffer[counter]) != 1) {
      *error = EXIT_FAILURE;
      return value;
    }
    counter++;
  }

  value = (uint32_t)buffer[0] | ((uint32_t)buffer[1] << 8)
  | ((uint32_t)buffer[2] << 16) | ((uint32_t)buffer[3] << 24);

  return value;
}
