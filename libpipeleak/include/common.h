// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef COMMON_H
#define COMMON_H

// Direcciones representadas de forma numerica.
#define NORTH 'N'
#define SOUTH 'S'
#define EAST 'E'
#define WEST 'W'

typedef unsigned int uint_t;

struct pipe {
  uint_t id;
  // Openings dependiendo de su direccionalidad.
  bool openings[4];
};

struct hydrant {
  uint_t row_position;
  uint_t col_position;
  char facing;
};

struct drain {
  uint_t row_position;
  uint_t col_position;
  char facing;
};

typedef struct pipe pipe_t;
typedef struct hydrant hydrant_t;
typedef struct drain drain_t;

struct level {
  uint_t rows;
  uint_t cols;
  uint_t hydrants_amount;
  uint_t drains_amount;

  pipe_t** map;
  hydrant_t* hydrants;
  drain_t* drains;
};

typedef struct level level_t;

int create_level_txt(char* file_name, level_t* level);
int create_level_binary(char* sfile_name, level_t* level);

void destroy_pipe_matrix(pipe_t** matrix, const uint_t rows);
pipe_t** create_pipe_matrix(const uint_t rows, const uint_t cols);
pipe_t id_to_pipe(uint_t pipe_id);

#endif
