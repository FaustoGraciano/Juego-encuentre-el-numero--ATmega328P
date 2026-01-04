//BEGIN FILE teclado.h
#include <stdint.h>
#include <avr/io.h>

uint8_t botonPresionado(uint8_t pos);

uint8_t KEYPAD_Scan (uint8_t *pkey);

static uint8_t KepadUpdate(void);

//END teclado.h