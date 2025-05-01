// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>

// Direcciones representadas de forma numerica.
#define NORTH 'N'
#define SOUTH 'S'
#define EAST 'E'
#define WEST 'W'

struct pipe {
  uint32_t id;
  // Openings dependiendo de su direccionalidad.
  bool openings[4];
};

struct hydrant {
  uint32_t row_position;
  uint32_t col_position;
  char facing;
};

struct drain {
  uint32_t row_position;
  uint32_t col_position;
  char facing;
};

typedef struct pipe pipe_t;
typedef struct hydrant hydrant_t;
typedef struct drain drain_t;

struct level {
  uint32_t rows;
  uint32_t cols;
  uint32_t hydrants_amount;
  uint32_t drains_amount;

  pipe_t** map;
  hydrant_t* hydrants;
  drain_t* drains;
};

typedef struct level level_t;

int create_level_txt(char* file_name, level_t* level);
int create_level_bin_file(char* file_name, level_t* level);
int create_level_bin_standard(level_t* level);

pipe_t** create_pipe_matrix(const uint32_t rows, const uint32_t cols);
void destroy_pipe_matrix(pipe_t** matrix, const uint32_t rows);

pipe_t id_to_pipe(uint32_t pipe_id);
void print_hex_le(uint32_t number, int* counter);
uint32_t read_hex_unsigned_int32(int* error);

#endif
