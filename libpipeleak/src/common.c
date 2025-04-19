// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include <common.h>

// Funcion para crear una matriz.
pipe_t** create_pipe_matrix(const size_t rows, const size_t cols) {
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
void destroy_pipe_matrix(pipe_t** matrix, const size_t rows) {
  for (size_t i = 0; i < rows; ++i) {
    free(matrix[i]);
  }
  free(matrix);
}

// Funcion para convertir un id a una pipe.
pipe_t id_to_pipe(char pipe_id) {
  pipe_t pipe = {
    .id = pipe_id,
    .opening_N = false,
    .opening_S = false,
    .opening_W = false,
    .opening_E = false,
  };

  switch (pipe_id) {
    case '1':
      pipe.opening_W = true;
      break;
    case '2':
      pipe.opening_S = true;
      break;
    case '3':
      pipe.opening_W = true;
      pipe.opening_S = true;
      break;
    case '4':
      pipe.opening_E = true;
      break;
    case '5':
      pipe.opening_W = true;
      pipe.opening_E = true;
      break;
    case '6':
      pipe.opening_S = true;
      pipe.opening_E = true;
      break;
    case '7':
      pipe.opening_W = true;
      pipe.opening_E = true;
      pipe.opening_S = true;
      break;
    case '8':
      pipe.opening_N = true;
      break;
    case '9':
      pipe.opening_N = true;
      pipe.opening_W = true;
      break;
    case 'A':
      pipe.opening_N = true;
      pipe.opening_S = true;
      break;
    case 'B':
      pipe.opening_N = true;
      pipe.opening_W = true;
      pipe.opening_S = true;
      break;
    case 'C':
      pipe.opening_N = true;
      pipe.opening_E = true;
      break;
    case 'D':
      pipe.opening_W = true;
      pipe.opening_N = true;
      pipe.opening_E = true;
      break;
    case 'E':
      pipe.opening_N = true;
      pipe.opening_E = true;
      pipe.opening_S = true;
      break;
    case 'F':
      pipe.opening_N = true;
      pipe.opening_W = true;
      pipe.opening_E = true;
      pipe.opening_S = true;
      break;
    default:
      break;
  }
  return pipe;
}
