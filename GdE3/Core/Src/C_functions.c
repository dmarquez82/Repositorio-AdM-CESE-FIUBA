/* ################## Guía de Ejercicios 3 ################## */

#include <stdint.h>

#define RETARDO_ECO 882     // 20 ms * 44100 muestras/s = 882 muestras

/* Ejercicio 1 */
uint32_t potencia(int16_t *vecIn, uint16_t longitud){
    uint32_t acumulador = 0;
    uint32_t resultado;

    for (uint32_t i = 0; i < longitud; i ++){
        acumulador += vecIn[i]*vecIn[i];    // Suma de los cuadrados
    }

    if (longitud > 0){
        resultado = acumulador/longitud;    // Se divide por N
    }
    else{
        resultado = 0;                      // Sin muestras: se evita dividir por cero
    }
    return resultado;
}

/* Ejercicio 2 */
void medDif(int8_t *e, int8_t *x, int8_t *y, uint16_t longitud){
    int16_t diferencia;                     // 16 bits: x - y va de -255 a 255, no entra en 8 bits

    for (uint32_t i = 0; i < longitud; i ++){
        diferencia = x[i] - y[i];
        // >> 1 (desplazamiento aritmético) en vez de / 2: redondea hacia -infinito,
        // igual que asr y shsub8. Con / 2 los negativos impares redondean hacia cero
        // y no coincidirían con Assembly (ej: -5/2 = -2, pero -5>>1 = -3)
        e[i] = diferencia >> 1;
    }
}

/* Ejercicio 3 */
void eco(int16_t *signal, int16_t *sig_eco, uint32_t lon){
    uint32_t limite;

    // Muestras 0 a 881: copia de la señal original (todavía no hay eco)
    if (lon < RETARDO_ECO){
        limite = lon;
    }
    else{
        limite = RETARDO_ECO;
    }
    for (uint32_t i = 0; i < limite; i ++){
        sig_eco[i] = signal[i];
    }

    // Desde la muestra 882: señal original + señal atrasada 882 muestras dividida por 2
    // (>> 1 por el mismo motivo que en el Ejercicio 2)
    for (uint32_t i = RETARDO_ECO; i < lon; i ++){
        sig_eco[i] = signal[i] + (signal[i - RETARDO_ECO] >> 1);
    }
}
