# Proyecto programado #1: Pipeleak

## Introducción

En 1989 la compañía británica *The Assembly Line* desarrolló el video juego ***Pipe Mania*** para la plataforma *Amiga*. Posteriormente fue distribuido a otras plataformas con el nombre de ***Pipe Dream***. El juego inspiró a otros desarrolladores y se ha producido una cantidad numerosa de adaptaciones. Todas ellas comparten el mismo principio. El jugador debe construir o reconstruir una tubería por donde pasará un fluido, usualmente agua. La tubería se construye sobre un área matricial, donde el fluido surge de una o más fuentes y debe llegar a uno o más destinos. El jugador pasará al siguiente nivel si el camino construido logra transportar el fluido desde las fuentes hasta los destinos sin fugas.

## Validador

El programa incluye un validador de niveles que recorre cada celda del mapa del juego. Si detecta una fuga, la reporta indicando la posición exacta en la que ocurre (es decir, la fila y la columna de la celda afectada) así como la dirección cardinal hacia donde se encuentra la fuga.

Un ejemplo de lo anterior sería lo  siguiente:

```leak 1 2 S```

En este contexto, una fuga se considera toda aquella apertura (de una tubería, hidrante o drenaje) que no posee una conexión hacia la cual "transportar" el flujo de agua.

## Conversión texto/binario

Para el futuro videojuego, los niveles se representarán en binario, ya que ahorra memoria, hace al videojuego más rápido incluso con niveles muy grandes, y sobre todo, dificulta a jugadores(as) escudriñar los niveles para adulterarlos o resolverlos haciendo trampa. Sin embargo, los niveles textuales también son útiles para facilitar al equipo de desarrollo la creación y el prueba de los niveles para el juego final. Por esto, se requiere que su software pueda convertir niveles de binario a texto y viceversa.

El programa, entonces, recibe un nivel en un formato determinado (ya sea binario o texto) y lo convierte al formato deseado.

Por ejemplo, suponga que el programa recibe el siguiente nivel:

``` C
5 5 2 2

1 3 N
3 5 E
5 3 S
3 1 W

0 0 A 0 0
0 0 A 0 0
5 5 F 5 5
0 0 A 0 0
0 0 A 0 0
```

Este podrá ser convertido a la siguiente representación binaria (en este caso se utiliza un volcado hexadecimal para facilitar la lectura):

```C
05 00 00 00 05 00 00 00 02 00 00 00 02 00 00 00 
01 00 00 00 03 00 00 00 4E 03 00 00 00 05 00 00 
00 45 05 00 00 00 03 00 00 00 53 03 00 00 00 01 
00 00 00 57 00 A0 00 0A 00 55 F5 50 0A 00 00 A0 
00
```

## Manual de usuario

Para utilizar el programa, usted podrá hacer uso del comando **```pipeleak```**. Este cuenta con dos opciones:

- **```validate```** Permite acceder al validador de niveles.

- **```convert```** Permite acceder a la conversión texto/binario.

En caso de ingresar una opción desconocida, el programa le indicará lo siguiente:

```error: action [input] is unknown. use --help for usage instructions.``` siendo ```input``` la acción desconocida.

Posteriormente, deberá indicarle al programa, mediante el uso de parámetros, la entrada y salida que se va a utilizar.

La estructura general del comando completo se ve de la siguiente forma:

```pipeleak <action> -i[i|b] <filename> -o[i|b] <filename>```

En donde ```-i``` corresponde al parámetro para especificar la entrada, e ```i|b``` para especificar el tipo. Por otro lado, ```-o``` corresponde al paramentro para especificar la salida, siguiendo la misma lógica para ```i|b```. En caso de ingresar un parámetro desconocido, el programa le sugerirá pedir ayuda.

Al lado de estos parámetros deberá ingresar la dirección del archivo, en caso de que se omita, se asumirá entrada o salida estándar. Además, si el usuario ingresa un archivo con una extensión que no corresponda al tipo de entrada/salida especificado, se le mostrará el siguiente mensaje:

```error: file extension does not match specified input [parameter]```

En general, se sigue la siguiente lógica:

### Entrada

- Si se provee el argumento ```-it file.txt```, el nivel debe leer del archivo de texto indicado por ```file.txt```. Si se provee el argumento ```-it``` pero se omite ```file.txt```, se cargará el nivel textual de la entrada estándar.

- Si se provee el argumento ```-ib file.bin```, el nivel debe leerse del archivo binario indicado por ```file.bin```. Si se provee el argumento ```-ib``` pero se omite ```file.bin```, se leerá el nivel binario de la entrada estándar.

- Si se provee el argumento ```-i filename```, el nivel debe leerse del archivo indicado por ```filename``` y se inferirá el formato a partir de la extensión del archivo: bin para binario, cualquier otra para texto. Si se provee el argumento ```-i``` pero se omite ```filename```, se leerá el nivel textual de la entrada estándar.

- Si no se provee ninguno de los anteriores, el nivel se leerá en forma textual de la entrada estándar.

### Salida

- Si se provee el argumento ```-ot file.txt```, el nivel debe imprimirse en el archivo de texto indicado por ```file.txt```, indiferentemente del formato de la entrada. Si se provee el argumento ```-ot``` pero se omite ```file.txt```, se imprimirá el nivel textual en la salida estándar.

- Si se provee el argumento ```-ob file.bin```, el nivel debe imprimirse en el archivo binario indicado por ```file.bin```, indiferentemente del formato de la entrada. Si se provee el argumento ```-ob``` pero se omite ```file.bin```, se imprimirá el nivel binario en la salida estándar.

- Si se provee el argumento ```-o filename```, el nivel debe imprimirse en el archivo indicado por ```filename``` que tendrá el mismo formato (textual o binario) que tiene la entrada. Si se provee el argumento ```-o``` pero se omite ```filename```, se imprimirá el nivel textual o binaria en la salida estándar.

- Si no se provee ninguno de los anteriores, el nivel debe imprimirse en forma textual en la salida estándar.

- Finalmente, si ingresa el parámetro ```--help``` se le mostrará el siguiente menú de ayuda:

```Uso: pipeleak <accion> [argumentos]
Acciones:
  validate        Valida un nivel.
  convert         Convierte entre formato binario y texto.

Opciones:
  -it <archivo>   Entrada en formato texto.
  -ib <archivo>   Entrada en formato binario.
  -ot <archivo>   Salida en formato texto.
  -ob <archivo>   Salida en formato binario.
  -i  <archivo>   Entrada determinada por la extensión.
  -o  <archivo>   Salida determinada por la extensión.
  --help          Muestra el modo de uso.
En caso de omitir un archivo, este se asumirá como entrada/salida estándar.
```

### Ejemplos de uso

Se tiene el siguiente nivel:

```C
6 6 4 4

1 3 N
1 4 N
3 6 E
4 6 E
6 3 S
6 4 S
3 1 W
4 1 W

0 0 A A 0 0
0 0 A A 0 0
5 5 6 3 5 5
5 5 C 9 5 5
0 0 A A 0 0
0 0 A A 0 0
```

Además, su representación binaria (en un volcado hexadecimal):

```C
05 00 00 00 05 00 00 00 02 00 00 00 02 00 00 00 
01 00 00 00 03 00 00 00 4E 03 00 00 00 05 00 00 
00 45 05 00 00 00 03 00 00 00 53 03 00 00 00 01 
00 00 00 57 00 A0 00 0A 00 55 F5 50 0A 00 00 A0 
00
```

***Validate:***

- ```pipeleak validate -it input00.txt -ot output00.txt``` En ```output00.txt``` se observará:

```C
leak 2 3 S
leak 2 4 S
leak 3 2 E
leak 3 5 W
leak 4 2 E
leak 4 5 W
leak 5 3 N
leak 5 4 N
```

- ```pipeleak validate -it input00.txt -ob output00.bin``` En ```output00.bin``` se observará (representado por un volcado hexadecimal):

```C
02 00 00 00 03 00 00 00 53
02 00 00 00 04 00 00 00 53
03 00 00 00 02 00 00 00 45
03 00 00 00 05 00 00 00 57
04 00 00 00 02 00 00 00 45
04 00 00 00 05 00 00 00 57
05 00 00 00 03 00 00 00 4E
05 00 00 00 04 00 00 00 4E
```

- ```pipeleak validate -ib input00.bin -ot output00.txt``` En ```output00.txt``` se observará:

```C
leak 2 3 S
leak 2 4 S
leak 3 2 E
leak 3 5 W
leak 4 2 E
leak 4 5 W
leak 5 3 N
leak 5 4 N
```

- ```pipeleak validate -ib input00.bin -ob output00.bin``` En ```output00.bin``` se observará:

```C
02 00 00 00 03 00 00 00 53
02 00 00 00 04 00 00 00 53
03 00 00 00 02 00 00 00 45
03 00 00 00 05 00 00 00 57
04 00 00 00 02 00 00 00 45
04 00 00 00 05 00 00 00 57
05 00 00 00 03 00 00 00 4E
05 00 00 00 04 00 00 00 4E
```

***Convert:***

Para hacer de los ejemplos algo más sencillo, se usará un nivel más pequeño:

```C
2 4 2 1

1 1 N
1 4 E
2 4 S

C 7 7 5
0 6 D 3
```

- ```pipeleak convert -i input00.bin -ot output00.txt```
El volcado hexadecimal de ```input00.bin``` es el siguiente:

```C
02 00 00 00 04 00 00 00 02 00 00 00 01 00 00 00
01 00 00 00 01 00 00 00 4e 01 00 00 00 04 00 00
00 45 02 00 00 00 04 00 00 00 53 c7 75 06 d3
```

Por lo tanto, la salida en ```output00.txt```:

```C
2 4 2 1

1 1 N
1 4 E
2 4 S

C 7 7 5
0 6 D 3
```

- ```pipeleak convert -ob -it input00.txt```
Lee en ``input00.txt`` el nivel del inicio e interpreta que la salida es estándar binaria, por lo que se imprime:

```C
02 00 00 00 04 00 00 00 02 00 00 00 01 00 00 00
01 00 00 00 01 00 00 00 4e 01 00 00 00 04 00 00
00 45 02 00 00 00 04 00 00 00 53 c7 75 06 d3
```

- ```pipeleak convert -ib -ob```
Tanto la entrada como la salida es estándar binaria, por lo que si el usuario ingresa el volcado hexadecimal del nivel del inicio, se puede esperar lo mismo en la salida.

- ```pipeleak convert -ot output00.txt -it```
El usuario ingresa en la entrada estándar el nivel del inicio de forma textual, el cual se le recuerda que es el siguiente:

```C
2 4 2 1

1 1 N
1 4 E
2 4 S

C 7 7 5
0 6 D 3
```

Lo mismo se verá reflejado en ```output00.txt```.

### Manejo de errores

***Comando de la biblioteca:***

Por lo general, el ingreso de una opción o parámetro desconocido terminará la ejecución del programa y se le sugerirá al usuario el uso de ```--help```. Un mensaje a esperar sería ```error: no action specified. provide an action or use the command --help for usage instructions.```

Asimismo, la extensión de un archivo deberá corresponder al tipo especificado por el parámetero. Es decir, si se ingresa ```-it``` se espera un archivo con extensión ```.txt```, de lo contrario, se considera una entrada errónea y se reportará con el mensaje: ```"error: file extension does not match specified input [%s]```, siendo ```%s``` el parámetro ingresado.

***Lectura de un nivel:***

Una entrada de datos iniciales inválida producirá el error: ```error: invalid data.```
Esto se refiere a omitir la cantidad de filas, columnas, hidrantes o drenajes.

Posteriormente, si no se ingresa un formáto válido para los datos de un hidrante/columna. Por ejemplo, ingresar ```1 N``` en lugar de ```1 3 N```, producirá el error ```error: invalid hydrant format``` o ```error: invalid drain format```. Además, la dirección de cada hidrante/drenaje debe corresponder a una dirección cardinal, de lo contrario, se reporta ```error: invalid direction: '%c'.```, siendo ```%c``` la dirección errónea.

Por otro lado, si el usuario ingresa menos datos de los esperados para hidrantes/drenajes. El programa lo reportará con el error ```error: not enough hydrant data.``` o bien ```error: not enough drain data.```

Para la matriz, cualquier entrada que no corresponda a un valor hexadecimal (0-F) o bien, si se ingresan menos datos de los esperados, se mostrará el error ```error: invalid matrix format.```

## Manual de desarrollador

### Estructura de archivos

***Proyecto:***

|  Recurso     | Descripción                     |
|--------------|---------------------------------|
| libpipeleak/ | Biblioteca del programa         |
| pipeleak/    | Comando usado por la biblioteca |
| testpipeleak/| Pruebas unitarias               |
| common/      | Archivos compartidos            |

***Libpipeleak:***

|  Recurso     | Contenidos                         |
|--------------|------------------------------------|
| build/       | Archivos objeto                    |
| design/      | Pseudocódigo                       |
| doc/         | Documentación                      |
| include/     | Archivos .h                        |
| lib/         | Biblioteca estática                |
| src/         | Archivos .c                        |
| doxyfile     | Archivo doxyfile para documentación|
| makefile     | Makefile del directorio            |

***Pipeleak:***

|  Recurso     | Contenidos                                    |
|--------------|-----------------------------------------------|
| bin/         | Ejecutable del comando usado por la biblioteca|
| build/       | Archivos objeto                               |
| design/      | Pseudocódigo                                  |
| tests/       | Casos de prueba                               |
| doc/         | Documentación                                 |
| include/     | Archivos .h                                   |
| src/         | Archivos .c                                   |
| makefile     | Makefile del directorio                       |

***Testpipeleak:***

|  Recurso     | Contenidos                           |
|--------------|--------------------------------------|
| bin/         | Ejecutable de las pruebas unitarias  |
| build/       | Archivos objeto                      |
| src/         | Archivos .c                          |
| makefile     | Makefile del directorio              |

## Instrucciones de uso

***Compilado:***

Para compilar la biblioteca, el comando y las pruebas unitarias, se debe ubicar en el directorio del proyecto y hacer uso del makefile con el comando en la terminal ```make```. Posteriormente, se generarán todos los archivos necesarios para la ejecución del programa.

***Ejecución del programa:***

El ejecutable del comando se encontrará en ```pipeleak/bin``` usted deberá ubicarse en este directorio en donde podrá, mediante el uso de la terminal, ejecutar el programa con los argumentos que desee y que ya fueron explicados en el **Manual de usuario**.

***Pruebas Unitarias:***

Las pruebas unitarias podrán ejecutarse en el directorio principal del proyecto haciendo uso del makefile. Utilice ```make unittest``` para compilar los archivos necesarios y ejecutar las pruebas. La terminal, posteriormente, le mostrará los resultados.

***Pruebas de caja negra:***

Con el makefile ubicado en el directorio principal del proyecto usted podrá ejecutar, rápidamente, las pruebas de caja negra para cada caso de prueba mediante el comando ```make bbt-txt``` en la terminal para los niveles en texto, o bien ```make bbt-bin``` si desea hacer lo mismo con los niveles en binario. Este procederá a realizar un ```validate``` a cada uno de los archivos de prueba y le mostrará el reporte de fugas (o solución) de cada nivel en salida estándar. Si usted quiere agregar un nuevo caso de prueba, deberá hacerlo en el directorio ```pipeleak/tests/``` creando una carpeta llamada ```levelNNN```, siendo ```NNN``` su enumeración. Dentro deberá almacenar su caso de prueba con el nombre ```input.txt``` o ```input.bin``` dependiendo del tipo deseado. Asimismo, agregue los archivos en donde se guardarán las salidas textuales y binarias. Finalmente, cree un archivo de texto en donde se muestre el resultado esperado en la validación de dicho nivel.

***Otros:***

Si desea realizar una limpieza en todos los directiorios, ubíquese en el directorio principal del proyecto y ejecute el comando en terminal ```make clean```. En caso de querer ejecutar nuevamente el programa, deberá crear sus archivos mediante el comando ```make```

Si desea analizar el código de los archivos ```.c``` y ```.h``` del proyecto con la herramienta ***cpplint***, utilice ```make lint```en el directorio principal del proyecto.

## Créditos

- **Nombre:** Josías Orozco Rivera
- **Carnet:** C4I127
- **Contacto:** [josias.orozco at ucr.ac.cr](josias.orozco@ucr.ac.cr)
- I-2025
