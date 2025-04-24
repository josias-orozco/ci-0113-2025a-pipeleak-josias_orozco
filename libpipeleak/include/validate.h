// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef VALIDATE_H
#define VALIDATE_H

#include <stdbool.h>
#include <common.h>

int validate_level_text(char* file_name, char* file_output, level_t* level);
int validate_level_binary(char* file_name, char* file_output, level_t* level);
void flow_analyzer(level_t* level, char* file_output);
void hydrant_leak_check(level_t* level, uint_t row, uint_t col, bool* leak_ptr,
  char direction);
void drain_leak_check(level_t* level, uint_t row, uint_t col, bool* leak_ptr,
  char direction);

#endif
