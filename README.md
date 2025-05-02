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

**```validate```** Permite acceder al validador de niveles.

**```convert```** Permite acceder a la conversión texto/binario.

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

-Si se provee el argumento ```-it file.txt```, el nivel debe leer del archivo de texto indicado por ```file.txt```. Si se provee el argumento ```-it``` pero se omite ```file.txt```, se cargará el nivel textual de la entrada estándar.

-Si se provee el argumento ```-ib file.bin```, el nivel debe leerse del archivo binario indicado por ```file.bin```. Si se provee el argumento ```-ib``` pero se omite ```file.bin```, se leerá el nivel binario de la entrada estándar.

-Si se provee el argumento ```-i filename```, el nivel debe leerse del archivo indicado por ```filename``` y se inferirá el formato a partir de la extensión del archivo: bin para binario, cualquier otra para texto. Si se provee el argumento ```-i``` pero se omite ```filename```, se leerá el nivel textual de la entrada estándar.

-Si no se provee ninguno de los anteriores, el nivel se leerá en forma textual de la entrada estándar.

### Salida

-Si se provee el argumento ```-ot file.txt```, el nivel debe imprimirse en el archivo de texto indicado por ```file.txt```, indiferentemente del formato de la entrada. Si se provee el argumento ```-ot``` pero se omite ```file.txt```, se imprimirá el nivel textual en la salida estándar.

-Si se provee el argumento ```-ob file.bin```, el nivel debe imprimirse en el archivo binario indicado por ```file.bin```, indiferentemente del formato de la entrada. Si se provee el argumento ```-ob``` pero se omite ```file.bin```, se imprimirá el nivel binario en la salida estándar.

-Si se provee el argumento ```-o filename```, el nivel debe imprimirse en el archivo indicado por ```filename``` que tendrá el mismo formato (textual o binario) que tiene la entrada. Si se provee el argumento ```-o``` pero se omite ```filename```, se imprimirá el nivel textual o binaria en la salida estándar.

-Si no se provee ninguno de los anteriores, el nivel debe imprimirse en forma textual en la salida estándar.

Finalmente, si ingresa el parámetro ```--help``` se le mostrará el siguiente menú de ayuda:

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

Para todos los ejemplos a continuación, se hará uso del siguiente nivel:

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

Y su representación binaria (en un volcado hexadecimal):

```C
05 00 00 00 05 00 00 00 02 00 00 00 02 00 00 00 
01 00 00 00 03 00 00 00 4E 03 00 00 00 05 00 00 
00 45 05 00 00 00 03 00 00 00 53 03 00 00 00 01 
00 00 00 57 00 A0 00 0A 00 55 F5 50 0A 00 00 A0 
00
```

***Validate:***

-```pipeleak validate -it input00.txt -ot output00.txt``` En ```output00.txt``` se observará:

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

-```pipeleak validate -it input00.txt -ob output00.bin``` En ```output00.bin``` se observará
 (representado por un volcado hexadecimal):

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

-```pipeleak validate -ib input00.bin -ot output00.txt``` En ```output00.txt``` se observará:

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

-```pipeleak validate -ib input00.bin -ot output00.bin``` En ```output00.bin``` se observará:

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

## Créditos

- **Nombre:** Josías Orozco Rivera
- **Carnet:** C4I127
- **Contacto:** [josias.orozco at ucr.ac.cr](josias.orozco@ucr.ac.cr)
- II-2024
