// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef ARGUMENT_ANALYZER_H
#define ARGUMENT_ANALYZER_H

#include <stdbool.h>

// Tipos de opciones.
typedef enum {
  action_invalid,  // 0
  action_validate,  // 1
  action_convert,  // 2
  action_help  // 3
} action_type;

// Registro de argumentos.
struct arguments {
  action_type action;

  bool is_input_binary;
  bool is_output_binary;
  char* file_input;
  char* file_output;
  bool input_checked;
  bool output_checked;
};

// Typedef para un registro de argumentos.
typedef struct arguments arg_data_t;

// Funcion para analizar argumentos.
int analyze_arguments(const int argc, char* argv[], arg_data_t* args);

int validate_file(const char* filename, const char* expected_extension);

// Funcion para imprimir ayuda en salida estandar.
void print_help(void);

// Funcion para definir el tipo de opcion ingresado.
action_type get_action(const char* action);

#endif
