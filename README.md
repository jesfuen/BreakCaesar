# BreakCaesar

Autor: Jesús de la Fuente Parrilla.

Fecha: 19/02/2026

## Instrucciones de compilación:

Para `caesar.c`:
```bash
gcc -g -c -Wall -Wshadow -Wvla caesar.c
```

Para `breakcaesar.c`: 
```bash
gcc -g -c -Wall -Wshadow -Wvla breakcaesar.c
```


## Instrucciones de enlazado

**IMPORTANTE:** `breakcaesar.o` se enlaza de manera distinta a `caesar.o` por el uso de `math` por lo que se recomienda usar el comando indicado en estas instrucciones.

Para `caesar.o`: 
```bash
gcc -g -o caesar caesar.o
```

Para `breakcaesar.o`: 
```bash
gcc -g -o breakcaesar breakcaesar.o -lm
```

## Uso

**IMPORTANTE:** Ambos programas leen de la entrada de estándar (`stdin`) por lo que se espera recibir el texto previamente a la ejecución de ambos binarios. También se recomienda **redirigir la salida del programa `caesar` a un fichero** para guardar el texto cifrado.

### Ejemplo de ejecución

``` bash
$> echo 'THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG'| ./caesar 23 > encrypted.txt

$> cat encrypted.txt | ./breakcaesar
23: 0.13080, 6, 2
```

Al finalizar la ejecución de `breakcaesar` se habrán generado uno o varios ficheros de texto plano en función de los candidatos ganadores con nombre `key-[clave ganadora].txt` conteniendo el texto descifrado.




