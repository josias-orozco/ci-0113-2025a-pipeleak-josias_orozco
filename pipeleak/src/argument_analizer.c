// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "argument_analizer.h"

int analyze_arguments(int argc, char* argv[]) {
  int error = EXIT_SUCCESS;

  // Registro para almacenar opciones.
  arg_data_t args = {
    .action = action_invalid,
    .is_input_binary = NULL,
    .is_output_binary = NULL,
    .file_input = NULL,
    .file_output = NULL,
  };

  // Obtiene la accion de la entrada.
  args.action = get_action(argv[0]);

  if (args.action == action_validate) {
    // Verificar si solicita ayuda
    for (int i = 1; i < argc; ++i) {
      if (strcmp(argv[i], "--help") == 0) {
        print_help();
        break;
      }





    
    }

  } else if (args.action == action_convert) {
      // Verificar si solicita ayuda
      for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--help") == 0) {
          print_help();
          break;
        }
      }
  } else if (args.action == action_help) {
    // Imprime la ayuda en salida estandar.
    print_help();
  } else {
    error = EXIT_FAILURE;
    printf("Acción inválida, ingrese --help para obtener ayuda.");
  }

  // Verificar si solicita ayuda
  for (int i = 0; i < argc; ++i) {
    if (strcmp(argv[i], "--help") == 0) {
      print_help();
      break;
    }
  }

  return error;
}

// Funcion para imprimir
void print_help() {
  printf("Uso: pipeleak <accion> [opciones]\n");
  printf("Acciones:\n");
  printf("  validate        Valida un nivel.\n");
  printf("  convert         Convierte entre formato binario y texto.\n");
  printf("\nOpciones:\n");
  printf("  -it <archivo>   Entrada en formato texto.\n");
  printf("  -ib <archivo>   Entrada en formato binario.\n");
  printf("  -ot <archivo>   Salida en formato texto.\n");
  printf("  -ob <archivo>   Salida en formato binario.\n");
  printf("  --help          Muestra el modo de uso.\n");
}

// Funcion para obtener la accion a realizar.
action_type get_action(char* action) {
  if (strcmp(action, "validate") == 0) return action_validate;
  if (strcmp(action, "convert") == 0) return action_convert;
  if (strcmp(action, "--help") == 0) return action_help;
  return action_invalid;
}
