// Copyright 2025 Josías Orozco <josias.orozco@ucr.ac.cr> CC-BY-4.0
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "argument_analizer.h"

int analyze_arguments(int argc, char* argv[], arg_data_t* args) {
  int error = EXIT_SUCCESS;

  // Análisis de la acción a realizar.
  if (argc < 2) {
    error = EXIT_FAILURE;
    fprintf(stderr,
      "error: no action specified. provide an action or use the command"
      "--help for usage instructions.\n");
    return error;
  } else {
    if (strcmp(argv[1], "validate") == 0) {
      args->action = action_validate;
    } else if (strcmp(argv[1], "convert") == 0) {
      args->action = action_convert;
    } else if (strcmp(argv[1], "--help") == 0) {
      args->action = action_help;
      print_help();
      error = EXIT_FAILURE;
      return error;
    } else {
      args->action = action_invalid;
      error = EXIT_FAILURE;
      fprintf(stderr,
        "error: action '%s' is unknown. use --help for usage"
        " instructions.\n",
      argv[1]);
      error = EXIT_FAILURE;
      return error;
    }

    // Intercambio de comandos en diferente orden.
    for (int i = 2; i < argc - 1; i++) {
      if (argv[i + 1] &&  argv[i][0] != '-' && argv[i + 1][0] == '-') {
        char* arg_aux = argv[i];
        argv[i] = argv[i + 1];
        argv[i + 1] = arg_aux;
        i = i + 2;
      }
    }

    // Verificar si algun argumento pide ayuda.
    for (int i = 2; i < argc; ++i) {
      if (strcmp(argv[i], "--help") == 0) {
        print_help();
        return error;
      }
    }

    // Leer cada argumento.
    for (int i = 2; i < argc; ++i) {
      if (argv[i][0] == '-') {
        // Si se ingrega el argumento de lectura de texto.
        if (strcmp(argv[i], "-it") == 0 && !args->input_checked) {
          args->input_checked = true;
          if (i + 1 < argc && argv[i + 1][0] != '-') {
            // Verificar la extensión del archivo.
            char* file_name = argv[i + 1];
            char* extension = strrchr(file_name, '.');

            if (extension != NULL) {
              if (strcmp(extension, ".txt") != 0) {
                fprintf(stderr, "error: file extension does not match"
                  " specified input [%s]\n", argv[i]);
              }
              return EXIT_FAILURE;
            } else {
              fprintf(stderr, "error: file [%s] has no extension.\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Verificar que el archivo exista.
            FILE* file = fopen(argv[i + 1], "r");
            if (file == NULL) {
              fprintf(stderr, "error: failed to load file [%s]\n",
                argv[i + 1]);
              fclose(file);
              return EXIT_FAILURE;
            }

            // Si no hay errores, guarda el archivo.
            args->file_input = argv[i + 1];
            ++i;
          } else {
            // Entrada estándar.
            args->file_input = NULL;
          }
        } else if (strcmp(argv[i], "-ib") == 0 && !args->input_checked) {
          args->input_checked = true;
          args->is_input_binary = true;
          if (i + 1 < argc && argv[i + 1][0] != '-') {
            // Verificar la extensión del archivo.
            char* file_name = argv[i + 1];
            char* extension = strrchr(file_name, '.');

            if (extension != NULL) {
              if (strcmp(extension, ".bin") != 0) {
                fprintf(stderr, "error: file extension does not match"
                  " specified input [%s]\n", argv[i]);
                return EXIT_FAILURE;
              }
            } else {
              fprintf(stderr, "error: file [%s] has no extension.\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Verificar que el archivo exista.
            FILE* file = fopen(argv[i + 1], "rb");
            if (file == NULL) {
              fprintf(stderr, "error: failed to load file [%s]\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Si no hay errores, guarda el archivo.
            args->file_input = argv[i + 1];
            ++i;
          } else {
            args->file_input = NULL;
          }
        } else if ((strcmp(argv[i], "-i") == 0) && !args->input_checked) {
          args->input_checked = true;
          if (i + 1 < argc && argv[i + 1][0] != '-') {
            char* file = argv[i + 1];
            char* extension = strrchr(file, '.');

            // Verificar la extensión del archivo.
            if (extension != NULL && strcmp(extension, ".bin") == 0) {
              args->is_input_binary = true;
              // Verificar que el archivo exista.
              FILE* file = fopen(argv[i + 1], "rb");
              if (file == NULL) {
                fprintf(stderr, "error: failed to load file [%s]\n",
                  argv[i + 1]);
                return EXIT_FAILURE;
              }
            } else if (extension != NULL && strcmp(extension, ".txt") == 0) {
              // Verificar que el archivo exista.
              FILE* file = fopen(argv[i + 1], "r");
              if (file == NULL) {
                fprintf(stderr, "error: failed to load file [%s]\n",
                  argv[i + 1]);
                return EXIT_FAILURE;
              }
            } else {
              fprintf(stderr, "error: file [%s] has no extension.\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Si no hay errores, guarda el archivo.
            args->file_input = argv[i + 1];
            ++i;
          } else {
            args->is_input_binary = false;
            args->file_input = NULL;
          }
        } else if (strcmp(argv[i], "-ob") == 0 && !args->output_checked) {
          args->output_checked = true;
          args->is_output_binary = true;
          if (i + 1 < argc && argv[i + 1][0] != '-') {
            // Verificar la extensión del archivo.
            char* file_name = argv[i + 1];
            char* extension = strrchr(file_name, '.');

            if (extension != NULL) {
              if (strcmp(extension, ".bin") != 0) {
                fprintf(stderr, "error: file extension does not match"
                  " specified input [%s]\n", argv[i]);
              }
              return EXIT_FAILURE;
            } else {
              fprintf(stderr, "error: file [%s] has no extension.\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Verificar que el archivo exista.
            FILE* file = fopen(argv[i + 1], "rb");
            if (file == NULL) {
              fprintf(stderr, "error: failed to load file [%s]\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Si no hay errores, guarda el archivo.
            args->file_output = argv[i + 1];
            ++i;
          } else {
            args->file_output = NULL;
          }
        } else if (strcmp(argv[i], "-ot") == 0 && !args->output_checked) {
          args->output_checked = true;
          if (i + 1 < argc && argv[i + 1][0] != '-') {
            // Verificar la extensión del archivo.
            char* file_name = argv[i + 1];
            char* extension = strrchr(file_name, '.');

            if (extension != NULL) {
              if (strcmp(extension, ".txt") != 0) {
                fprintf(stderr, "error: file extension does not match"
                  " specified input [%s]\n", argv[i]);
              }
              return EXIT_FAILURE;
            } else {
              fprintf(stderr, "error: file [%s] has no extension.\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Verificar que el archivo exista.
            FILE* file = fopen(argv[i + 1], "r");
            if (file == NULL) {
              fprintf(stderr, "error: failed to load file [%s]\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Si no hay errores, guarda el archivo.
            args->file_output = argv[i + 1];
            ++i;
          } else {
            args->file_output = NULL;
          }
        } else if (strcmp(argv[i], "-o") == 0 && !args->output_checked) {
          args->output_checked = true;
          if (i + 1 < argc && argv[i + 1][0] != '-') {
            char* file = argv[i + 1];
            char* extension = strrchr(file, '.');

            // Verificar la extensión del archivo.
            if (extension != NULL && strcmp(extension, ".bin") == 0) {
              args->is_output_binary = true;

              // Verificar que el archivo exista.
              FILE* file = fopen(argv[i + 1], "rb");
              if (file == NULL) {
                fprintf(stderr, "error: failed to load file [%s]\n",
                  argv[i + 1]);
                return EXIT_FAILURE;
              }

            } else if (extension != NULL & strcomp(extension, ".txt") == 0) {
              // Verificar que el archivo exista.
              FILE* file = fopen(argv[i + 1], "r");
              if (file == NULL) {
                fprintf(stderr, "error: failed to load file [%s]\n",
                  argv[i + 1]);
                return EXIT_FAILURE;
              }
            } else {
              fprintf(stderr, "error: file [%s] has no extension.\n",
                argv[i + 1]);
              return EXIT_FAILURE;
            }

            // Si no hay errores, guarda el archivo.
            args->file_output = argv[i + 1];
            ++i;
          } else {
            args->file_output = NULL;
            args->is_output_binary = false;
          }
        }
      }
    }

    // todo verificar casos especificos.
    if (!args->input_checked) {
      args->is_input_binary = false;
      args->file_input = NULL;
    }
    if (!args->output_checked) {
        args->is_output_binary = false;
        args->file_output = NULL;
    }
  }
  return error;
}

// Funcion para imprimir
void print_help() {
  printf("Uso: pipeleak <accion> [argumentos]\n");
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
