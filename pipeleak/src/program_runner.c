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

  // Análisis de argumentos.
  error = analyze_arguments(argc, argv);
  if (error = EXIT_FAILURE) {
    return error;
  }

  if (args.action == action_validate) {
    // Entrada estándar.
    if (args.file_input == NULL) {
      if (args.is_input_binary) {
        error = validate_level_binary_standard();  // TODO(ME)
      } else {
        error = validate_level_text(NULL, args.file_output,
          args.is_output_binary, &level);
      }
    // Entrada .txt
    } else if (args.file_input != NULL && args.is_input_binary == false) {
      error = validate_level_text(args.file_input, args.file_output,
        args.is_output_binary, &level);
    // Entrada .bin
    } else if (args.file_input != NULL && args.is_input_binary) {
      error = validate_level_binary();  // TODO(ME)
    }
  } else if (args.action == action_convert) {
    // convert.
  } else if (args.action == action_help) {
    print_help();
    error = EXIT_FAILURE;
  }

  return error;
}
