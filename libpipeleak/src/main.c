#include "validate.h"
#include <stdlib.h>
#include "convert.h"

int main() {
  int error = EXIT_SUCCESS;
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
  //validate_level_text("tests/input00.txt", NULL, true, &level);
  error = convert_to_binary_standard("tests/input00.txt", false, &level);
  return error;
}
