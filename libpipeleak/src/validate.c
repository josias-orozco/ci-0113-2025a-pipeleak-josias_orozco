// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include <validate.h>


int validate_level_text(char* file_name) {
  int error = EXIT_SUCCESS;

  // Crea el nivel.
  level_t level = create_level_txt(file_name, &error);
  if (error == EXIT_FAILURE) {
    return error;
  }

  // Validacion del nivel.
  for (int i = 0; i < level.sources_amount; ++i) {
    int x = level.sources[i].row_position;
    int y = level.sources[i].col_position;
    bool leak = flow_analyzer(&level, x, y);
  }


  // Libera memoria.
  free(level.sources);
  free(level.drains);
  destroy_pipe_matrix(level.map, level.rows);

  return error;
}

void validate_level_binary(char* file_name);
void validate_level_standard(void);


// Funcion para crear un nivel desde un txt.
level_t create_level_txt(char* file_name, int* error) {
  int error_aux = EXIT_SUCCESS;

  // Registro del nivel del juego.
  level_t level = {
    .rows = 0,
    .cols = 0,
    .sources_amount = 0,
    .drains_amount = 0,
    .map = NULL,
    .drains = NULL,
    .sources = NULL
  };

  // Lectura del archivo.
  FILE* file = fopen(file_name, "r");

  if (file != NULL) {
    // Lectura de datos iniciales del nivel.
    fscanf(file, "%zu %zu %zu %zu\n\n", &level.rows, &level.cols,
      &level.sources_amount, &level.drains_amount);

    // Manejo de niveles invalidos.
    if (level.sources_amount <= 0) {
      error_aux = EXIT_FAILURE;
      printf("invalid level\n");
      *error = error_aux;
      return level;
    } else if (level.drains_amount <= 0) {
      error_aux = EXIT_FAILURE;
      printf("invalid level\n");
      *error = error_aux;
      return level;
    }

    // Designacion de memoria para las estructuras de datos.
    level.map = create_pipe_matrix(level.rows, level.cols);
    level.sources = (source_t*)calloc(level.sources_amount, sizeof(source_t));
    level.drains = (drain_t*)calloc(level.drains_amount, sizeof(drain_t));

    // Almacena la informacion de las fuentes.
    for (int i = 0; i < level.sources_amount; ++i) {
      // Auxiliar para almacenar las fuentes.
      source_t source_aux = {
        .row_position = 0,
        .col_position = 0,
        .facing_N = false,
        .facing_S = false,
        .facing_W = false,
        .facing_E = false
      };

      char direction;
      fscanf(file, "%zu %zu %c\n", &source_aux.row_position,
        &source_aux.col_position, &direction);

      switch (direction) {
        case NORTH: source_aux.facing_N = true; break;
        case SOUTH: source_aux.facing_S = true; break;
        case WEST: source_aux.facing_W = true; break;
        case EAST: source_aux.facing_E = true; break;
        default:
          printf("Dirección de fuente inválida.");
          error_aux = EXIT_FAILURE;
          break;
      }
      level.sources[i] = source_aux;
    }

    // Almacena la informacion de las fuentes.
    for (int i = 0; i < level.drains_amount; ++i) {
      // Auxiliar para almacenar las fuentes.
      drain_t drain_aux = {
        .row_position = 0,
        .col_position = 0,
        .facing_N = false,
        .facing_S = false,
        .facing_W = false,
        .facing_E = false
      };

      char direction;
      fscanf(file, "%zu %zu %c\n", &drain_aux.row_position,
        &drain_aux.col_position, &direction);

      switch (direction) {
        case NORTH: drain_aux.facing_N = true; break;
        case SOUTH: drain_aux.facing_S = true; break;
        case WEST: drain_aux.facing_W = true; break;
        case EAST: drain_aux.facing_E = true; break;
        default:
          printf("Dirección de drenaje inválida.");
          error_aux = EXIT_FAILURE;
          break;
      }
      level.drains[i] = drain_aux;
    }

    for (int i = 0; i < level.rows; ++i) {
      for (int j = 0; j < level.cols; ++j) {
        char id_aux;
        (j != level.cols - 1)
        ? fscanf(file, "%c ", &id_aux)
        : fscanf(file, "%c\n", &id_aux);

        level.map[i][j] = id_to_pipe(id_aux);
      }
    }
  } else {
    printf("Error al abrir el archivo.\n");
    error_aux = EXIT_FAILURE;
  }
  *error = error_aux;
  return level;
}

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
    .active_flow = false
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

bool flow_analyzer(level_t* level, int pos_x, int pos_y) {
  bool leak = false;
  level->map[pos_x][pos_y].active_flow = true;

  // Flow hacia el norte.
  if (level->map[pos_x][pos_y].opening_N) {
    if (pos_x - 1 < 0) {
      bool dead_end = true;
      // Verifica si conecta con un source
      for (int i = 0; i < level->sources_amount; ++i) {
        if (pos_x == level->sources[i].row_position
          && pos_y == level->sources[i].col_position) {
          if (level->sources[i].facing_N) {
              dead_end = false;
              break;
          } else {
              leak = true;
              printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, NORTH);
              break;
          }
        }
      }

      if (dead_end) {
        // Verifica si conecta con un drain.
        for (int i = 0; i < level->drains_amount; ++i) {
          if (pos_x == level->drains[i].row_position
            && pos_y == level->drains[i].col_position) {
            if (level->drains[i].facing_N) {
                dead_end = false;
                break;
            } else {
                leak = true;
                printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, NORTH);
                break;
            }
          }
        }
      }

      if (dead_end) {
        leak = true;
        printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, NORTH);
      }
    } else if (level->map[pos_x - 1][pos_y].opening_S) {
        if (!level->map[pos_x - 1][pos_y].active_flow) {
          leak = flow_analyzer(level, pos_x - 1, pos_y);
        }
    } else {
      leak = true;
      printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, NORTH);
    }
  }

  // Flow hacia el sur.
  if (level->map[pos_x][pos_y].opening_S) {
    if (pos_x + 1 >= level->rows) {
      bool dead_end = true;
      // Verifica si conecta con un source
      for (int i = 0; i < level->sources_amount; ++i) {
        if (pos_x == level->sources[i].row_position
          && pos_y == level->sources[i].col_position) {
          if (level->sources[i].facing_S) {
              dead_end = false;
              break;
          } else {
              leak = true;
              printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, SOUTH);
              break;
          }
        }
      }

      if (dead_end) {
        // Verifica si conecta con un drain.
        for (int i = 0; i < level->drains_amount; ++i) {
          if (pos_x == level->drains[i].row_position
            && pos_y == level->drains[i].col_position) {
            if (level->drains[i].facing_S) {
                dead_end = false;
                break;
            } else {
                leak = true;
                printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, SOUTH);
                break;
            }
          }
        }
      }

      if (dead_end) {
        leak = true;
        printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, SOUTH);
      }
    } else if (level->map[pos_x + 1][pos_y].opening_N) {
        if (!level->map[pos_x + 1][pos_y].active_flow) {
          leak = flow_analyzer(level, pos_x + 1, pos_y);
        }
    } else {
      leak = true;
      printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, SOUTH);
    }
  }

  // Flow hacia el oeste.
  if (level->map[pos_x][pos_y].opening_W) {
    if (pos_y - 1 < 0) {
      bool dead_end = true;
      // Verifica si conecta con un source
      for (int i = 0; i < level->sources_amount; ++i) {
        if (pos_x == level->sources[i].row_position
          && pos_y == level->sources[i].col_position) {
          if (level->sources[i].facing_W) {
              dead_end = false;
              break;
          } else {
              leak = true;
              printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, WEST);
              break;
          }
        }
      }

      if (dead_end) {
        // Verifica si conecta con un drain.
        for (int i = 0; i < level->drains_amount; ++i) {
          if (pos_x == level->drains[i].row_position
            && pos_y == level->drains[i].col_position) {
            if (level->drains[i].facing_W) {
                dead_end = false;
                break;
            } else {
                leak = true;
                printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, WEST);
                break;
            }
          }
        }
      }

      if (dead_end) {
        leak = true;
        printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, WEST);
      }
    } else if (level->map[pos_x][pos_y - 1].opening_E) {
        if (!level->map[pos_x][pos_y - 1].active_flow) {
          leak = flow_analyzer(level, pos_x, pos_y - 1);
        }
    } else {
      leak = true;
      printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, WEST);
    }
  }

  // Flow hacia el este.
  if (level->map[pos_x][pos_y].opening_E) {
    if (pos_y + 1 >= level->cols) {
      bool dead_end = true;
      // Verifica si conecta con un source
      for (int i = 0; i < level->sources_amount; ++i) {
        if (pos_x == level->sources[i].row_position
          && pos_y == level->sources[i].col_position) {
          if (level->sources[i].facing_E) {
              dead_end = false;
              break;
          } else {
              leak = true;
              printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, EAST);
              break;
          }
        }
      }

      if (dead_end) {
        // Verifica si conecta con un drain.
        for (int i = 0; i < level->drains_amount; ++i) {
          if (pos_x == level->drains[i].row_position
            && pos_y == level->drains[i].col_position) {
            if (level->drains[i].facing_E) {
                dead_end = false;
                break;
            } else {
                leak = true;
                printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, EAST);
                break;
            }
          }
        }
      }

      if (dead_end) {
        leak = true;
        printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, EAST);
      }
    } else if (level->map[pos_x][pos_y + 1].opening_W) {
        if (!level->map[pos_x][pos_y + 1].active_flow) {
          leak = flow_analyzer(level, pos_x, pos_y + 1);
        }
    } else {
      leak = true;
      printf("leak %d %d %c\n", pos_x + 1, pos_y + 1, EAST);
    }
  }
  return leak;
}
