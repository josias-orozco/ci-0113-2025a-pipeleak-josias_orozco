// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef VALIDATE_H
#define VALIDATE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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
  bool active_flow;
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

int validate_level_text(char* file_name);
void validate_level_binary(char* file_name);
void validate_level_standard(void);
void destroy_pipe_matrix(pipe_t** matrix, const size_t rows);
pipe_t** create_pipe_matrix(const size_t rows, const size_t cols);
pipe_t id_to_pipe(char id);
level_t create_level_txt(char* file_name, int* error);
bool flow_analyzer(level_t** level, int pos_x, int pos_y);

#endif
