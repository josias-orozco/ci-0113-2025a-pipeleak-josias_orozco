// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef COMMON_H
#define COMMON_H

#include <stdlib.h>

#define NORTH 'N'
#define SOUTH 'S'
#define WEST  'W'
#define EAST  'E'

struct pipe {
  char id;
  bool opening_N;
  bool opening_S;
  bool opening_W;
  bool opening_E;
};

struct source {
  int row_position;
  int col_position;
  bool facing_N;
  bool facing_S;
  bool facing_W;
  bool facing_E;
};

struct drain {
  int row_position;
  int col_position;
  bool facing_N;
  bool facing_S;
  bool facing_W;
  bool facing_E;
};

struct level {
  size_t rows;
  size_t cols;
  size_t sources_amount;
  size_t drains_amount;

  pipe_t** map;
  source_t* sources;
  drain_t* drains;
};

typedef struct pipe pipe_t;
typedef struct source source_t;
typedef struct drain drain_t;
typedef struct level level_t;

pipe_t** create_pipe_matrix(const size_t rows, const size_t cols);
void destroy_pipe_matrix(pipe_t** matrix, const size_t rows);
pipe_t id_to_pipe(char id);

#endif
