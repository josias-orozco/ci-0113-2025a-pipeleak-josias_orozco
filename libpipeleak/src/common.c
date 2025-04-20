// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include <common.h>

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
  pipe.openings[3] = (pipe.id & 0x01) != 0;  // WEST
  pipe.openings[1] = (pipe.id & 0x02) != 0;  // SOUTH
  pipe.openings[2] = (pipe.id & 0x04) != 0;  // EAST
  pipe.openings[0] = (pipe.id & 0x08) != 0;  // NORTH

  return pipe;
}
