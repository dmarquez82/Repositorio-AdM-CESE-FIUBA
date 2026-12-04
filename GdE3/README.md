## GdE3 – Guía de Ejercicios 3 (NUCLEO-F446RE)

Proyecto STM32CubeIDE para probar la Guía de Ejercicios 3 (Uso de instrucciones DSP en Assembly) en la NUCLEO-F446RE.

**Archivos de trabajo:**
- `Core/Inc/functions_ge3.h`: datos de prueba y prototipos (provisto en Clase7; se agregan los prototipos en C)
- `Core/Src/C_functions.c`: funciones en C
- `Core/Src/ASM_functions.S`: funciones en Assembly y en Assembly con instrucciones DSP
- `Core/Src/main.c`: llamadas de prueba y medición de ciclos con `DWT->CYCCNT` (bloque `USER CODE BEGIN 2`)

**Ejercicios (los desafíos opcionales no se implementan):**
- Ej. 1 `potencia`: potencia media de una señal de 16 bits. DSP: `smlad`.
- Ej. 2 `medDif`: diferencia media de dos señales de 8 bits. DSP: `shsub8`.
- Ej. 3 `eco`: eco con retardo de 20 ms (882 muestras a 44,1 kHz). DSP: `shadd16` + `sadd16`.

**Importar en CubeIDE:** File → Import → General → Existing Projects into Workspace → seleccionar la carpeta `GdE3`.
Para probar: Debug As → STM32 C/C++ Application, poner un breakpoint al final del bloque `USER CODE 2` y comparar en *Variables* los resultados y los ciclos de C, Assembly y DSP.
