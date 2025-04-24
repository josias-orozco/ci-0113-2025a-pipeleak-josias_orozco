#include "validate.h"
#include <stdlib.h>
#include <validate.h>

int main() {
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

  validate_level_text("tests/input00.txt", NULL, &level);
  return 0;
}
