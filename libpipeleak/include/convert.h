// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdbool.h>
#include <common.h>

int convert_to_text(char* file_name, char* file_output, bool ib,
  level_t* level);
int convert_to_binary_standard(char* file_name, bool ib,
  level_t* level);
int convert_to_binary_file(char* file_name, char* file_output, bool ib,
  level_t* level);
