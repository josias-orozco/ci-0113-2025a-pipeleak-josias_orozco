// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "common.h"

// Espera que dos argumentos sean iguales.
#define EXPECTED_EQUAL(expr_1, expr_2) do { \
  if ((expr_1) != (expr_2)) { \
    fprintf(stderr, "%s == %s, FAILED\n", #expr_1, #expr_2); \
  } \
} while (0)

// Espera que dos argumentos sean diferentes.
#define EXPECTED_DIFFERENT(expr_1, expr_2) do { \
  if ((expr_1) == (expr_2)) { \
    fprintf(stderr, "%s != %s, FAILED\n", #expr_1, #expr_2); \
  } \
} while (0)

// Espera un error.
#define EXPECTED_ERROR(expr) do { \
  if ((expr) == 0) { \
    fprintf(stderr, "%s expected to FAIL, but SUCCEEDED\n", #expr); \
  } \
} while (0)

// Espera que no haya error.
#define EXPECTED_NO_ERROR(expr) do { \
  if ((expr) != 0) { \
    fprintf(stderr, "%s expected to SUCCEED, but FAILED\n", #expr); \
  } \
} while (0)

void test_id_to_pipe();
void test_matrix_creation();
void test_read_uint32_hex_standard();


int main() {
  test_id_to_pipe();
  test_matrix_creation();
  test_read_uint32_hex_standard();

  return 0;
}

// Subrutina para testear la creación de una tubería a partir de un ID.
void test_id_to_pipe() {
  pipe_t pipe;

  // ID = 0. Espera que la tubería no tenga ninguna apertura.
  pipe = id_to_pipe(0x00);
  EXPECTED_EQUAL(pipe.openings[0], false);
  EXPECTED_EQUAL(pipe.openings[1], false);
  EXPECTED_EQUAL(pipe.openings[2], false);
  EXPECTED_EQUAL(pipe.openings[3], false);

  // ID = 15(F). Espera que la tubería tenga todas las aperturas.
  pipe = id_to_pipe(0x0F);
  EXPECTED_EQUAL(pipe.openings[0], true);
  EXPECTED_EQUAL(pipe.openings[1], true);
  EXPECTED_EQUAL(pipe.openings[2], true);
  EXPECTED_EQUAL(pipe.openings[3], true);

  // ID = 5. Espera que la tubería tenga apertura en EAST Y WEST
  pipe = id_to_pipe(0x05);
  EXPECTED_EQUAL(pipe.openings[0], false);
  EXPECTED_EQUAL(pipe.openings[1], true);
  EXPECTED_EQUAL(pipe.openings[2], false);
  EXPECTED_EQUAL(pipe.openings[3], true);
}

// Subrutina para testear la creación de una matriz.
void test_matrix_creation() {
  uint32_t rows = 10;
  uint32_t cols = 10;

  // Espera que la matriz se haya creado exitosamente.
  pipe_t** matrix_1 = create_pipe_matrix(rows, cols);
  EXPECTED_DIFFERENT(matrix_1, NULL);
  destroy_pipe_matrix(matrix_1, rows);

  rows = 120;
  cols = 120;

  // Espera que la matriz se haya creado exitosamente.
  pipe_t** matrix_2 = create_pipe_matrix(rows, cols);
  EXPECTED_DIFFERENT(matrix_2, NULL);
  destroy_pipe_matrix(matrix_2, rows);
}

// Subrutina para testear la lectura de un uint32 hex de la entrada estándar.
void test_read_uint32_hex_standard() {
  int error = EXIT_SUCCESS;
  char number_1[] = "02 00 00 00";  // uint32 a leer en hex.
  FILE* stdin_aux = stdin;

  // Caso 1: entrada válida.
  FILE* mem_input = fmemopen((void*)number_1, strlen(number_1), "r");
  stdin = mem_input;

  uint32_t value = read_hex_unsigned_int32(&error);

  // Espera una lectura adecuada del hex, así como de su valor.
  EXPECTED_NO_ERROR(error);
  EXPECTED_EQUAL(value, 2);
  fclose(mem_input);

  // Caso 2: entrada inválida.
  char number_2[] = "03 00 00";
  error = EXIT_SUCCESS;  // Reinicio.

  mem_input = fmemopen((void*)number_2, strlen(number_2), "r");
  stdin = mem_input;

  // Espera una entrada errónea, ya que no se ingresa la cantidad de bits
  // necesaria.
  value = read_hex_unsigned_int32(&error);
  EXPECTED_ERROR(error);

  // Restaura la entrada estándar.
  stdin = stdin_aux;
  fclose(mem_input);
}
