// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef COMMON_H
#define COMMON_H

#include <stdlib.h>

#include <stdbool.h>

// Direcciones representadas de forma numerica.
#define NORTH 'N'
#define SOUTH 'S'
#define EAST 'E'
#define WEST 'W'

typedef unsigned int uint_t;

struct pipe {
  char id;
  // Openings dependiendo de su direccionalidad.
  bool openings[4];
};

struct source {
  uint_t row_position;
  uint_t col_position;
  char facing;
};

struct drain {
  uint_t row_position;
  uint_t col_position;
  char facing;
};

struct level {
  uint_t rows;
  uint_t cols;
  uint_t sources_amount;
  uint_t drains_amount;

  pipe_t** map;
  source_t* sources;
  drain_t* drains;
};

typedef struct pipe pipe_t;
typedef struct source source_t;
typedef struct drain drain_t;
typedef struct level level_t;

pipe_t** create_pipe_matrix(const uint_t rows, const uint_t cols);
void destroy_pipe_matrix(pipe_t** matrix, const uint_t rows);
pipe_t id_to_pipe(uint_t pipe_id);

#endif
