// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdlib.h>
#include <stdbool.h>
#include "program_runner.h"

int main(int argc, char* argv[]) {
  int error = EXIT_SUCCESS;
  error = run_progam(argc, argv);

  return error;
}
