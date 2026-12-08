/* ################## Guía de Ejercicios 3 ################## */
.text
.syntax unified
.thumb

/* Exportar funciones*/
.global asm_potencia
.global asm_potencia_DSP
.global asm_medDif
.global asm_medDif_DSP
.global asm_eco
.global asm_eco_DSP

/* Ejercicio 1 */
// Prototipo en archivo .h:
// uint32_t asm_potencia(int16_t *vecIn, uint16_t longitud)

// Parámetros recibidos
//	r0: dirección del vector de entrada
//	r1: longitud del vector (N)

// Uso de registros:
//	r2 --> acumulador de los cuadrados
//	r3 --> contador de iteraciones
//	r4 --> muestra actual

// Valor de retorno: potencia de la señal (0 si no hay muestras)
.thumb_func
	asm_potencia:
		push {r4}                // Se resguardan en el stack solo los registros que se usan (r4)
		mov r2, #0               // Acumulador = 0

		// Guarda de seguridad
		cbz r0, _fin1            // Si vecIn es una dirección nula, se devuelve 0
		cbz r1, _fin1            // Si no hay muestras, se devuelve 0 (evita dividir por cero)

		mov r3, r1               // Contador = longitud

	_loop1:
		ldrsh r4, [r0], #2       // r4 = *vecIn (16 bits con signo); vecIn++
		mla r2, r4, r4, r2       // Acumulador += muestra * muestra
		subs r3, #1              // Contador --
		bne _loop1               // Quedan muestras?

		udiv r2, r2, r1          // Potencia = acumulador / N

	_fin1:
		mov r0, r2               // Se devuelve el resultado en r0
		pop {r4}                 // Se recuperan los valores de los registros
		bx lr

// Prototipo en archivo .h:
// uint32_t asm_potencia_DSP(int16_t *vecIn, uint16_t longitud)

// Parámetros recibidos
//	r0: dirección del vector de entrada
//	r1: longitud del vector (N, siempre par)

// Uso de registros:
//	r2 --> acumulador de los cuadrados
//	r3 --> contador de iteraciones (de a 2 muestras)
//	r4 --> paquete de 2 muestras de 16 bits

// Valor de retorno: potencia de la señal (0 si no hay muestras)
.thumb_func
	asm_potencia_DSP:
		push {r4}                // Se resguardan en el stack solo los registros que se usan (r4)
		mov r2, #0               // Acumulador = 0

		// Guarda de seguridad
		cbz r0, _fin1_dsp        // Si vecIn es una dirección nula, se devuelve 0
		lsr r3, r1, #1           // Contador = longitud/2 (se procesan 2 muestras por iteración)
		cbz r3, _fin1_dsp        // Si hay menos de 2 muestras, se devuelve 0

	_loop1_dsp:
		ldr r4, [r0], #4         // r4 = x[n+1]:x[n] (2 muestras de 16 bits); vecIn += 2
		smlad r2, r4, r4, r2     // Acumulador += x[n]*x[n] + x[n+1]*x[n+1]
		subs r3, #1              // Contador --
		bne _loop1_dsp           // Quedan pares de muestras?
		// Acumulador de 32 bits: puede desbordar con señales de gran amplitud
		// (cada cuadrado llega a 2^30). Criterio confirmado con el profesor.

		udiv r2, r2, r1          // Potencia = acumulador / N

	_fin1_dsp:
		mov r0, r2               // Se devuelve el resultado en r0
		pop {r4}                 // Se recuperan los valores de los registros
		bx lr

/* Ejercicio 2 */
// Prototipo en archivo .h:
// void asm_medDif(int8_t *e, int8_t *x, int8_t *y, uint16_t longitud)

// Parámetros recibidos
//	r0: dirección del vector de salida e
//	r1: dirección del vector x
//	r2: dirección del vector y
//	r3: longitud de los vectores

// Uso de registros:
//	r4 --> muestra de x / resultado
//	r5 --> muestra de y

// Valor de retorno: void
.thumb_func
	asm_medDif:
		push {r4, r5}            // Se resguardan en el stack solo los registros que se usan (r4 y r5)

		// Guarda de seguridad
		cbz r0, _exit2           // Salir si e es una dirección nula
		cbz r1, _exit2           // Salir si x es una dirección nula
		cbz r2, _exit2           // Salir si y es una dirección nula
		cbz r3, _exit2           // Salir si longitud = 0

	_loop2:
		ldrsb r4, [r1], #1       // r4 = *x (8 bits con signo, extendido a 32); x++
		ldrsb r5, [r2], #1       // r5 = *y (8 bits con signo, extendido a 32); y++
		sub r4, r4, r5           // r4 = x - y (en 32 bits no desborda: va de -255 a 255)
		asr r4, r4, #1           // r4 = (x - y)/2 (desplazamiento aritmético: conserva el signo)
		strb r4, [r0], #1        // *e = r4 (8 bits); e++
		subs r3, #1              // longitud --
		bne _loop2               // Quedan muestras?

	_exit2:
		pop {r4, r5}             // Se recuperan los valores de los registros
		bx lr

// Prototipo en archivo .h:
// void asm_medDif_DSP(int8_t *e, int8_t *x, int8_t *y, uint16_t longitud)

// Parámetros recibidos
//	r0: dirección del vector de salida e
//	r1: dirección del vector x
//	r2: dirección del vector y
//	r3: longitud de los vectores (múltiplo de 4)

// Uso de registros:
//	r4 --> paquete de 4 muestras de x / resultado
//	r5 --> paquete de 4 muestras de y

// Valor de retorno: void
.thumb_func
	asm_medDif_DSP:
		push {r4, r5}            // Se resguardan en el stack solo los registros que se usan (r4 y r5)

		// Guarda de seguridad
		cbz r0, _exit2_dsp       // Salir si e es una dirección nula
		cbz r1, _exit2_dsp       // Salir si x es una dirección nula
		cbz r2, _exit2_dsp       // Salir si y es una dirección nula
		lsr r3, r3, #2           // Contador = longitud/4 (se procesan 4 muestras por iteración)
		cbz r3, _exit2_dsp       // Salir si hay menos de 4 muestras

	_loop2_dsp:
		ldr r4, [r1], #4         // r4 = 4 muestras de x (8 bits c/u); x += 4
		ldr r5, [r2], #4         // r5 = 4 muestras de y (8 bits c/u); y += 4
		shsub8 r4, r4, r5        // En cada uno de los 4 bytes: (x - y)/2 con signo
		                         // (la resta se hace internamente con 9 bits: no desborda)
		str r4, [r0], #4         // Se guardan los 4 resultados; e += 4
		subs r3, #1              // Contador --
		bne _loop2_dsp           // Quedan paquetes?

	_exit2_dsp:
		pop {r4, r5}             // Se recuperan los valores de los registros
		bx lr

/* Ejercicio 3 */
// El eco está atrasado 20 ms: 0.020 s * 44100 muestras/s = 882 muestras.
// Muestras 0 a 881: copia de la señal original.
// Desde la muestra 882: sig_eco[n] = signal[n] + signal[n - 882]/2

// Prototipo en archivo .h:
// void asm_eco(int16_t *signal, int16_t *sig_eco, uint32_t lon)

// Parámetros recibidos
//	r0: dirección de la señal original
//	r1: dirección de la señal con eco
//	r2: longitud de las señales

// Uso de registros:
//	r3 --> índice de la muestra actual (n)
//	r4 --> muestra atrasada / resultado
//	r5 --> retardo (882 muestras)
//	r6 --> índice de la muestra atrasada (n - 882) / muestra actual

// Valor de retorno: void
.thumb_func
	asm_eco:
		push {r4 - r6}           // Se resguardan en el stack solo los registros que se usan (r4 a r6)

		// Guarda de seguridad
		cbz r0, _exit3           // Salir si signal es una dirección nula
		cbz r1, _exit3           // Salir si sig_eco es una dirección nula

		mov r5, #882             // r5 = retardo en muestras (882 no se puede usar como inmediato en cmp)
		mov r3, #0               // n = 0

	_loopCopia3:
		cmp r3, r2               // Se llegó al final de la señal?
		bhs _exit3               // Si n >= lon, termina (señal más corta que el retardo)
		cmp r3, r5               // Se llegó a la muestra 882?
		bhs _loopEco3            // Si n >= 882, empieza el eco
		ldrh r4, [r0, r3, LSL #1] // r4 = signal[n]
		strh r4, [r1, r3, LSL #1] // sig_eco[n] = signal[n] (copia sin eco)
		add r3, #1               // n++
		b _loopCopia3

	_loopEco3:
		cmp r3, r2               // Se llegó al final de la señal?
		bhs _exit3               // Si n >= lon, termina
		sub r6, r3, r5           // r6 = n - 882
		ldrsh r4, [r0, r6, LSL #1] // r4 = signal[n - 882] (16 bits con signo)
		asr r4, r4, #1           // r4 = signal[n - 882]/2 (desplazamiento aritmético)
		ldrsh r6, [r0, r3, LSL #1] // r6 = signal[n]
		add r4, r4, r6           // r4 = signal[n] + signal[n - 882]/2
		strh r4, [r1, r3, LSL #1] // sig_eco[n] = r4
		add r3, #1               // n++
		b _loopEco3

	_exit3:
		pop {r4 - r6}            // Se recuperan los valores de los registros
		bx lr

// Prototipo en archivo .h:
// void asm_eco_DSP(int16_t *signal, int16_t *sig_eco, uint32_t lon)

// Parámetros recibidos
//	r0: dirección de la señal original (puntero a la muestra actual)
//	r1: dirección de la señal con eco
//	r2: longitud de las señales (par)

// Uso de registros:
//	r3 --> contador de iteraciones (de a 2 muestras)
//	r4 --> paquete de 2 muestras atrasadas / resultado
//	r5 --> retardo (882) / paquete de 2 muestras actuales
//	r6 --> puntero a la muestra atrasada (n - 882)
//	r7 --> cero (para dividir por 2 con shadd16)

// Valor de retorno: void
.thumb_func
	asm_eco_DSP:
		push {r4 - r7}           // Se resguardan en el stack solo los registros que se usan (r4 a r7)

		// Guarda de seguridad
		cbz r0, _exit3_dsp       // Salir si signal es una dirección nula
		cbz r1, _exit3_dsp       // Salir si sig_eco es una dirección nula

		mov r6, r0               // r6 = puntero a la muestra atrasada (arranca en signal[0])
		mov r5, #882             // r5 = retardo en muestras

		// Parte 1: copia de las muestras 0 a 881, de a 2 por iteración
		mov r3, r2               // Cantidad a copiar = lon...
		cmp r3, r5
		bls _copiaDSP            // ...si lon <= 882
		mov r3, r5               // De lo contrario, se copian 882
	_copiaDSP:
		lsr r3, r3, #1           // Contador = cantidad/2
		cbz r3, _ecoDSP
	_loopCopia3_dsp:
		ldr r4, [r0], #4         // 2 muestras de la señal; signal += 2
		str r4, [r1], #4         // Se copian sin eco; sig_eco += 2
		subs r3, #1              // Contador --
		bne _loopCopia3_dsp

		// Parte 2: eco desde la muestra 882, de a 2 muestras por iteración.
		// Como 882 es par, r0 y r6 quedan siempre alineados a 32 bits.
	_ecoDSP:
		subs r3, r2, r5          // Muestras con eco = lon - 882
		bls _exit3_dsp           // Si lon <= 882, no hay eco
		lsr r3, r3, #1           // Contador = (lon - 882)/2
		cbz r3, _exit3_dsp
		mov r7, #0               // r7 = 0

	_loopEco3_dsp:
		ldr r4, [r6], #4         // r4 = 2 muestras atrasadas: signal[n-882+1]:signal[n-882]
		// Desafío oculto mencionado en clase por el profesor: cómo dividir por 2 con datos empaquetados.
		// No se usa asr sobre el registro: con 2 muestras empaquetadas, el bit 16
		// pasaría al bit 15 y corrompería el signo de la muestra baja.
		// shadd16 con 0 divide por 2 cada media palabra por separado.
		shadd16 r4, r4, r7       // En cada media palabra: (muestra + 0)/2 -> divide por 2 con signo
		ldr r5, [r0], #4         // r5 = 2 muestras actuales: signal[n+1]:signal[n]
		sadd16 r4, r5, r4        // En cada media palabra: actual + atrasada/2
		str r4, [r1], #4         // Se guardan las 2 muestras con eco; sig_eco += 2
		subs r3, #1              // Contador --
		bne _loopEco3_dsp        // Quedan pares de muestras?

	_exit3_dsp:
		pop {r4 - r7}            // Se recuperan los valores de los registros
		bx lr


/* Comparación de ciclos (DWT->CYCCNT, NUCLEO-F446RE a 84 MHz, compilación Debug -O0)

   Ejercicio            |   C    |  ASM   |  DSP
   ---------------------+--------+--------+-------
   1 - Potencia (N=10)  |    514 |     93 |    62
   2 - medDif (N=16)    |    787 |    169 |    62
   3 - Eco (N=2048)     |  93005 |  29209 |  9913

Conclusiones:
- Las tres versiones dan el mismo resultado en los tres ejercicios.
- ASM es entre 3 y 6 veces más rápido que C.
- DSP mejora sobre ASM según cuántas muestras procesa cada instrucción.
- Sin configurar nada del nivel de optimización del compilador, se observa claramente
  la mejora en cantidad de ciclos utilizados al implementar ASM y luego DSP.
*/
