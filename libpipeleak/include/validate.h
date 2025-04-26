// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#ifndef VALIDATE_H
#define VALIDATE_H

#include <stdbool.h>
#include <common.h>
#include <stdint.h>

int validate_level_text(char* file_name, char* file_output, bool ob,
  level_t* level);
int validate_level_binary_file(char* file_name, char* file_output, bool ob,
  level_t* level);
int validate_level_binary_standard(char* file_output, bool ob,
  level_t* level);

void flow_analyzer(level_t* level, char* file_output, bool ob);
void hydrant_leak_check(level_t* level, uint32_t row, uint32_t col,
  bool* leak_ptr, char direction, bool ob, char* file_output);
void drain_leak_check(level_t* level, uint32_t row, uint32_t col,
  bool* leak_ptr, char direction, bool ob, char* file_output);
void leak_reporter(uint32_t row, uint32_t col, char direction,
  char* file_output, bool ob);
#endif
