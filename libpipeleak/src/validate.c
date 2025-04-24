// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#include <validate.h>
#include <common.h>

int validate_level_text(char* file_name, char* file_output, level_t* level) {
  int error = EXIT_SUCCESS;

  // Crea el nivel.
  error = create_level_txt(file_name, level);
  if (error == EXIT_FAILURE) {
    fprintf(stderr, "error: failed to load level.\n");
    return error;
  }

  // Validacion del nivel.
  flow_analyzer(level, file_output);

  // Libera memoria.
  free(level->hydrants);
  free(level->drains);
  destroy_pipe_matrix(level->map, level->rows);

  return error;
}

void validate_level_binary(char* file_name);
void validate_level_standard(void);

// Función para analizar un nivel.
void flow_analyzer(level_t* level, char* file_output) {
  bool leak = false;
  // Analisis de cada pipe.
  for (uint_t i = 0; i < level->rows; ++i) {
    for (uint_t j = 0; j < level->cols; ++j) {
      if (level->map[i][j].openings[0]) {
        if (i == 0) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hydrant
          for (uint_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == NORTH) {
                  dead_end = false;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, NORTH);
                    found = true;
                    leak = true;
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
                      leak = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, NORTH);
            leak = true;
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i - 1][j].openings[2]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, NORTH);
          leak = true;
          // TODO(me): Agregar el resto de leaks.
        }
      } else {
          // Verifica si el hydrant o drain tienen leaks.
          hydrant_leak_check(level, i, j, &leak, NORTH);
          drain_leak_check(level, i, j, &leak, NORTH);
      }
      if (level->map[i][j].openings[1]) {
        if (j + 1 >= level->cols) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hydrant
          for (uint_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == EAST) {
                  dead_end = false;
                  leak = true;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
                    found = true;
                    leak = true;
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
                      leak = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
            leak = true;
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i][j + 1].openings[3]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
          leak = true;
          // TODO(me): Agregar el resto de leaks.
        }
      } else {
          if (j + 1 < level->cols) {
            if (level->map[i][j + 1].openings[3]) {
              fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, EAST);
              level->map[i][j + 1].openings[3] = false;
            }
          }
          // Verifica si el hydrant o drain tienen leaks.
          hydrant_leak_check(level, i, j, &leak, EAST);
          drain_leak_check(level, i, j, &leak, EAST);
      }
      if (level->map[i][j].openings[2]) {
        if (i + 1 >= level->rows) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hydrant
          for (uint_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == SOUTH) {
                  dead_end = false;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
                    found = true;
                    leak = true;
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
                      leak = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
            leak = true;
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i + 1][j].openings[0]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
          leak = true;
          // TODO(me): Agregar el resto de leaks.
        }
      } else {
          if (i + 1 < level->rows) {
            if (level->map[i + 1][j].openings[0]) {
              fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, SOUTH);
              level->map[i + 1][j].openings[0] = false;
            }
          }
          // Verifica si el hydrant o drain tienen leaks.
          hydrant_leak_check(level, i, j, &leak, SOUTH);
          drain_leak_check(level, i, j, &leak, SOUTH);
      }
      if (level->map[i][j].openings[3]) {
        if (j == 0) {
          bool dead_end = true;
          bool found = false;
          // Verifica si conecta con un hydrant
          for (uint_t k = 0; k < level->hydrants_amount; ++k) {
            if (i == level->hydrants[k].row_position - 1
              && j == level->hydrants[k].col_position - 1) {
              if (level->hydrants[k].facing == WEST) {
                  dead_end = false;
                  break;
              } else {
                  if (file_output == NULL) {
                    fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, WEST);
                    found = true;
                    leak = true;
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
                      leak = true;
                      // TODO(me): Agregar el resto de leaks.
                      break;
                    }
                }
              }
            }
          }
          if (dead_end && !found) {
            fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, WEST);
            leak = true;
            // TODO(me): Agregar el resto de leaks.
          }
        } else if (!level->map[i][j - 1].openings[1]) {
          fprintf(stderr, "leak %u %u %c\n", i + 1, j + 1, WEST);
          leak = true;
          // TODO(me): Agregar el resto de leaks.
        }
      } else {
          // Verifica si el hydrant o drain tienen leaks.
          hydrant_leak_check(level, i, j, &leak, WEST);
          drain_leak_check(level, i, j, &leak, WEST);
      }
    }
  }
  if (!leak) {
    printf("solved\n");
  }
}

void hydrant_leak_check(level_t* level, uint_t row, uint_t col, bool* leak_ptr,
  char direction) {
  // Verifica si el hydrant tiene leak.
  for (uint_t s = 0; s < level->hydrants_amount; ++s) {
    if (level->hydrants[s].row_position - 1 == row
      && level->hydrants[s].col_position -1 == col) {
        if (level->hydrants[s].facing == direction) {
          fprintf(stderr, "leak %u %u %c\n", row + 1, col + 1,
            direction);
          *leak_ptr = true;
          break;
          // TODO(me): Agregar el resto de leaks.
        }
    }
  }
}

void drain_leak_check(level_t* level, uint_t row, uint_t col, bool* leak_ptr,
  char direction) {
  // Verifica si el drain tiene leak.
  for (uint_t d = 0; d < level->drains_amount; ++d) {
    if (level->drains[d].row_position - 1 == row
      && level->drains[d].col_position -1 == col) {
        if (level->drains[d].facing == direction) {
          fprintf(stderr, "leak %u %u %c\n", row + 1, col + 1,
            direction);
          *leak_ptr = true;
          break;
          // TODO(me): Agregar el resto de leaks.
        }
    }
  }
}
