// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef VALIDATE_H
#define VALIDATE_H

#include <stdbool.h>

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

typedef struct pipe pipe_t;
typedef struct source source_t;
typedef struct drain drain_t;

struct level {
  uint_t rows;
  uint_t cols;
  uint_t sources_amount;
  uint_t drains_amount;

  pipe_t** map;
  source_t* sources;
  drain_t* drains;
};

typedef struct level level_t;

int validate_level_text(char* file_name, char* file_output);
void validate_level_binary(char* file_name);
void validate_level_standard(void);
void destroy_pipe_matrix(pipe_t** matrix, const uint_t rows);
pipe_t** create_pipe_matrix(const uint_t rows, const uint_t cols);
pipe_t id_to_pipe(uint_t pipe_id);
level_t create_level_txt(char* file_name, int* error);
void flow_analyzer(level_t* level, char* file_output);

#endif
