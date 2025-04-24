// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0

#include <stdlib.h>
#include <stdbool.h>

#include "program_runner.h"
#include "validate.h";
#include "common.h";
#include "argument_analizer.h"


int run_progam(int argc, char* argv[]) {
  int error = EXIT_SUCCESS;
  // Registro para almacenar argumentos.
  arg_data_t args = {
    .action = action_invalid,
    .is_input_binary = false,
    .is_output_binary = false,
    .file_input = NULL,
    .file_output = NULL,
    .input_checked = false,
    .output_checked = false
  };

  // Registro del nivel del juego.
  level_t level = {
    .rows = 0,
    .cols = 0,
    .hydrants_amount = 0,
    .drains_amount = 0,
    .map = NULL,
    .drains = NULL,
    .hydrants = NULL
  };

  error = analyze_arguments(argc, argv);
  if (error != EXIT_FAILURE) {
    // Entrada estándar.
    if (args.file_input == NULL) {
      
     
    } else if (args.file_input != NULL) {  // Entrada de archivo
      
    } 

  }
