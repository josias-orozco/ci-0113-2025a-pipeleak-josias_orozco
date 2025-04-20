// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include <validate.h>

int validate_level_text(char* file_name, char* file_output) {
  int error = EXIT_SUCCESS;

  // Crea el nivel.
  level_t level = create_level_txt(file_name, &error);
  if (error == EXIT_FAILURE) {
    fprintf(stderr, "ERROR: Error al procesar el nivel.\n");
    return error;
  }

  // Validacion del nivel.
  flow_analyzer(&level, file_output);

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

  if (file == NULL) {
    fprintf(stderr, "ERROR: No se pudo abrir el archivo [%s]\n", file_name);
    error_aux = EXIT_FAILURE;
    return level;  // Evita la creación del nivel.
  }

  // Lectura de datos iniciales del nivel.
  if (fscanf(file, "%u %u %u %u\n", &level.rows, &level.cols,
    &level.sources_amount, &level.drains_amount) != 4)  {
      fprintf(stderr, "ERROR: Datos inválidos o insuficientes argumentos.\n");

      if (file_name != NULL) {
        fclose(file);
      }
      error_aux = EXIT_FAILURE;
      return level;  // Evita la creación del nivel.
  }


  // Designacion de memoria para las estructuras de datos.
  // TODO(me): FALTA EVITAR SEGMENTATION EN SOURCES Y DRAINS
  level.map = create_pipe_matrix(level.rows, level.cols);
  level.sources = (source_t*)calloc(level.sources_amount, sizeof(source_t));
  level.drains = (drain_t*)calloc(level.drains_amount, sizeof(drain_t));

  // Almacena la informacion de las fuentes.
  for (uint_t i = 0; i < level.sources_amount; ++i) {
    // Auxiliar para almacenar las fuentes.
    source_t source_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };

    char direction;

    if (fscanf(file, "%u %u %c\n", &source_aux.row_position,
      &source_aux.col_position, &direction) != 3) {
        fprintf(stderr, "ERROR: Formato inválido para la fuente %d.\n", i + 1);
        if (file_name != NULL) fclose(file);
        error_aux = EXIT_FAILURE;
      }

    switch (direction) {
      case 'N': source_aux.facing = 'N'; break;
      case 'S': source_aux.facing = 'S'; break;
      case 'E': source_aux.facing = 'E'; break;
      case 'W': source_aux.facing = 'W'; break;
      default:
        fprintf(stderr, "ERROR: Dirección inválida: '%c'.\n", direction);
        error_aux = EXIT_FAILURE;
        break;
    }
    level.sources[i] = source_aux;
  }

  // Almacena la informacion de los drenajes..
  for (uint_t i = 0; i < level.drains_amount; ++i) {
    // Auxiliar para almacenar los drenajes..
    drain_t drain_aux = {
      .row_position = 0,
      .col_position = 0,
      .facing = '\0'
    };

    char direction;
    if (fscanf(file, "%u %u %c\n", &drain_aux.row_position,
      &drain_aux.col_position, &direction) != 3) {
        fprintf(stderr, "ERROR: Formato inválido para el drenaje %u.\n", i + 1);
        if (file_name != NULL) fclose(file);
        error_aux = EXIT_FAILURE;
        return level;  // Evita la creación del nivel.
      }

    switch (direction) {
      case 'N': drain_aux.facing = 'N'; break;
      case 'S': drain_aux.facing = 'S'; break;
      case 'E': drain_aux.facing = 'E'; break;
      case 'W': drain_aux.facing = 'W'; break;
      default:
        fprintf(stderr, "ERROR: Dirección inválida: '%c'.\n", direction);
        error_aux = EXIT_FAILURE;
        return level;  // Evita la creación del nivel.
    }
    level.drains[i] = drain_aux;
  }

  // Lectura de la matriz.
  for (uint_t i = 0; i < level.rows; ++i) {
    for (uint_t j = 0; j < level.cols; ++j) {
      uint_t id_aux;
      if (fscanf(file, "%x", &id_aux) != 1) {
        fprintf(stderr, "ERROR: Formato de matriz inválido.\n");
        if (file_name != NULL) fclose(file);
        error_aux = EXIT_FAILURE;
        return level;  // Evita la creación del nivel.
      }

      level.map[i][j] = id_to_pipe(id_aux);
    }
  }

  *error = error_aux;
  return level;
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

// Función para analizar un nivel.
void flow_analyzer(level_t* level, char* file_output) {
  // Analisis de cada source
  for (uint_t i = 0; i < level->sources_amount; ++i) {
    uint_t row_aux = level->sources[i].row_position - 1;
    uint_t col_aux = level->sources[i].col_position - 1;
    char facing_aux = level->sources[i].facing;

    switch (facing_aux) {
      case NORTH:
        if (!level->map[row_aux][col_aux].openings[0]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, NORTH);
        }
        break;
      case EAST:
        if (!level->map[row_aux][col_aux].openings[1]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, EAST);
        }
        break;
      case SOUTH:
        if (!level->map[row_aux][col_aux].openings[2]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, SOUTH);
        }
        break;
      case WEST:
        if (!level->map[row_aux][col_aux].openings[3]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, WEST);
        }
        break;
      default:
        break;
    }
  }

  // Analisis de cada drain.
  for (uint_t i = 0; i < level->drains_amount; ++i) {
    uint_t row_aux = level->drains[i].row_position - 1;
    uint_t col_aux = level->drains[i].col_position - 1;
    char facing_aux = level->drains[i].facing;

    switch (facing_aux) {
      case NORTH:
        if (!level->map[row_aux][col_aux].openings[0]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, NORTH);
        }
        break;
      case EAST:
        if (!level->map[row_aux][col_aux].openings[1]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, EAST);
        }
        break;
      case SOUTH:
        if (!level->map[row_aux][col_aux].openings[2]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, SOUTH);
        }
        break;
      case WEST:
        if (!level->map[row_aux][col_aux].openings[3]) {
          fprintf(stderr, "leak %u %u %c\n", row_aux + 1, col_aux + 1, WEST);
        }
        break;
      default:
        break;
    }
  }
  // Analisis de cada pipe.
  for (uint_t i = 0; i < level->rows; ++i) {
    for (uint_t j = 0; j < level->cols; ++j) {
      if (level->map[i][j].openings[0]) {
        if (i == 0) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un source
          for (uint_t k = 0; k < level->sources_amount; ++k) {
            if (i == level->sources[k].row_position - 1
              && j == level->sources[k].col_position - 1) {
              if (level->sources[k].facing == NORTH) {
                  dead_end = false;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, NORTH);
                    found = true;
                    // TODO(me): Agregar el resto de leaks.
                    break;
                  }
              }
            }
          }
          if (dead_end) {
            // Verifica si conecta con un drain.
            for (uint_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == NORTH) {
                    dead_end = false;
                    break;
                } else {
                    if (file_output == NULL) {
                      fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, NORTH);
                      found = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, NORTH);
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i - 1][j].openings[2]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, NORTH);
          // TODO(me): Agregar el resto de leaks.
        }
      }
      if (level->map[i][j].openings[1]) {
        if (j + 1 >= level->cols) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un source
          for (uint_t k = 0; k < level->sources_amount; ++k) {
            if (i == level->sources[k].row_position - 1
              && j == level->sources[k].col_position - 1) {
              if (level->sources[k].facing == EAST) {
                  dead_end = false;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
                    found = true;
                    // TODO(me): Agregar el resto de leaks.
                    break;
                  }
              }
            }
          }
          if (dead_end) {
            // Verifica si conecta con un drain.
            for (uint_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == EAST) {
                    dead_end = false;
                    break;
                } else {
                    if (file_output == NULL) {
                      fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
                      found = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i][j + 1].openings[3]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
          // TODO(me): Agregar el resto de leaks.
        }
      }
      if (level->map[i][j].openings[2]) {
        if (i + 1 >= level->rows) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un source
          for (uint_t k = 0; k < level->sources_amount; ++k) {
            if (i == level->sources[k].row_position - 1
              && j == level->sources[k].col_position - 1) {
              if (level->sources[k].facing == SOUTH) {
                  dead_end = false;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
                    found = true;
                    // TODO(me): Agregar el resto de leaks.
                    break;
                  }
              }
            }
          }
          if (dead_end) {
            // Verifica si conecta con un drain.
            for (uint_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == SOUTH) {
                    dead_end = false;
                    break;
                } else {
                    if (file_output == NULL) {
                      fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
                      found = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i + 1][j].openings[0]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
          // TODO(me): Agregar el resto de leaks.
        }
      }
      if (level->map[i][j].openings[3]) {
        if (j == 0) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un source
          for (uint_t k = 0; k < level->sources_amount; ++k) {
            if (i == level->sources[k].row_position - 1
              && j == level->sources[k].col_position - 1) {
              if (level->sources[k].facing == WEST) {
                  dead_end = false;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, WEST);
                    found = true;
                    // TODO(me): Agregar el resto de leaks.
                    break;
                  }
              }
            }
          }
          if (dead_end) {
            // Verifica si conecta con un drain.
            for (uint_t k = 0; k < level->drains_amount; ++k) {
              if (i == level->drains[k].row_position - 1
                && j == level->drains[k].col_position - 1) {
                if (level->drains[k].facing == WEST) {
                    dead_end = false;
                    break;
                } else {
                    if (file_output == NULL) {
                      fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, WEST);
                      found = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, WEST);
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i][j - 1].openings[1]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, WEST);
          // TODO(me): Agregar el resto de leaks.
        }
      }
    }
  }
}
