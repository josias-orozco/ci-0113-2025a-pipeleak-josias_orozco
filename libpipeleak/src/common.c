// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdlib.h>
#include <stdbool.h>
#include <common.h>
#include <stdio.h>

// Funcion para crear un nivel desde un txt.
int create_level_txt(char* file_name, level_t* level) {
  int error = EXIT_SUCCESS;

  // Lectura del archivo.
  FILE* file = (file_name != NULL) ? fopen(file_name, "r"): stdin;

  if (file_name == NULL) {
    printf("level data format:\n");
    printf("rows columns hydrants_amount drains_amount\n");
    printf("(empty line)\n");
    printf("[hydrant (one per line)]: row column facing\n");
    printf("[drain (one per line)]: row column facing\n");
    printf("(empty line)\n");
    printf("hex format pipe matrix, following (row x col structure)\n");
  }

  if (file == NULL) {
    if (file_name != NULL) {
        fprintf(stderr, "error: failed to load file [%s]\n", file_name);
    } else {
        fprintf(stderr, "error: invalid data.\n");
    }
    error = EXIT_FAILURE;
    return error;
  }

  // Lectura de datos iniciales del nivel.
  if (fscanf(file, "%u %u %u %u\n", &level->rows, &level->cols,
    &level->hydrants_amount, &level->drains_amount) != 4)  {
      fprintf(stderr, "error: invalid data.\n");

      if (file_name != NULL) {
        fclose(file);
      }
      error = EXIT_FAILURE;
      return error;  // Evita la creación del nivel.
  }


  // Designacion de memoria para las estructuras de datos.
  // TODO(me): FALTA EVITAR SEGMENTATION EN HYDRANTS Y DRAINS
  level->map = create_pipe_matrix(level->rows, level->cols);
  level->hydrants = (hydrant_t*)calloc(level->hydrants_amount,
    sizeof(hydrant_t));
  level->drains = (drain_t*)calloc(level->drains_amount, sizeof(drain_t));

  // Almacena la informacion de las fuentes.
  for (uint_t i = 0; i < level->hydrants_amount; ++i) {
    // Auxiliar para almacenar las fuentes.
    // TODO(me) revisar que esten en los bordes.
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
        error = EXIT_FAILURE;
        return error;
      }

    if (hydrant_aux.row_position == 0 ||
      hydrant_aux.row_position == level->rows - 1 ||
      hydrant_aux.col_position == 0 ||
      hydrant_aux.col_position == level->cols - 1) {
      switch (direction) {
        case 'N': hydrant_aux.facing = 'N'; break;
        case 'S': hydrant_aux.facing = 'S'; break;
        case 'E': hydrant_aux.facing = 'E'; break;
        case 'W': hydrant_aux.facing = 'W'; break;
        default:
          fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
          error = EXIT_FAILURE;
          return error;
      }
      level->hydrants[i] = hydrant_aux;
    } else {
      fprintf(stderr, "error: invalid hydrant (%u, %u)\n",
        hydrant_aux.row_position, hydrant_aux.col_position);
      if (file_name != NULL) fclose(file);
      error = EXIT_FAILURE;
    }
  }

  // Almacena la informacion de los drenajes..
  for (uint_t i = 0; i < level->drains_amount; ++i) {
    // Auxiliar para almacenar los drenajes..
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
        error = EXIT_FAILURE;
        return error;  // Evita la creación del nivel.
      }

    switch (direction) {
      case 'N': drain_aux.facing = 'N'; break;
      case 'S': drain_aux.facing = 'S'; break;
      case 'E': drain_aux.facing = 'E'; break;
      case 'W': drain_aux.facing = 'W'; break;
      default:
        fprintf(stderr, "error: invalid direction: '%c'.\n", direction);
        error = EXIT_FAILURE;
        return error;  // Evita la creación del nivel.
    }
    level->drains[i] = drain_aux;
  }

  // Lectura de la matriz.
  for (uint_t i = 0; i < level->rows; ++i) {
    for (uint_t j = 0; j < level->cols; ++j) {
      uint_t id_aux;
      if (fscanf(file, "%x", &id_aux) != 1) {
        fprintf(stderr, "error: invalid matrix format.\n");
        if (file_name != NULL) fclose(file);
        error = EXIT_FAILURE;
        return error;  // Evita la creación del nivel.
      }

      level->map[i][j] = id_to_pipe(id_aux);
    }
  }
  return error;
}

// Funcion para crear una matriz.
pipe_t** create_pipe_matrix(const uint_t rows, const uint_t cols) {
  pipe_t** matrix = (pipe_t**)calloc(rows, sizeof(pipe_t*));
  if (matrix != NULL) {
    for (size_t i = 0; i < rows; ++i) {
      matrix[i] = (pipe_t*)calloc(cols, sizeof(pipe_t));
      if (matrix[i] == NULL) {
        // Liberar memoria.
        destroy_pipe_matrix(matrix, i - 1);
        matrix = NULL;
        break;
      }
    }
  }
  return matrix;
}

// Funcion para liberar la memoria asignada a una matriz.
void destroy_pipe_matrix(pipe_t** matrix, const uint_t rows) {
  for (size_t i = 0; i < rows; ++i) {
    free(matrix[i]);
  }
  free(matrix);
}

// Funcion para convertir un id a una pipe.
pipe_t id_to_pipe(uint_t pipe_id) {
  pipe_t pipe = {
    .id = pipe_id,
  };
  pipe.openings[0] = (pipe.id & 0x08) != 0;  // NORTH
  pipe.openings[1] = (pipe.id & 0x04) != 0;  // EAST
  pipe.openings[2] = (pipe.id & 0x02) != 0;  // SOUTH
  pipe.openings[3] = (pipe.id & 0x01) != 0;  // WEST

  return pipe;
}
