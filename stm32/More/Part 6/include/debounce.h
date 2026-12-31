#ifndef DEBOUNCE_H
#define DEBOUNCE_H

#include "stm32f1xx_hal.h"

uint8_t debounce_read(GPIO_TypeDef *port, uint16_t pin); // mt1
uint8_t button_is_pressed(void);        // mt2

#endif
