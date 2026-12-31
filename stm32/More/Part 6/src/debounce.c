#include "debounce.h"

uint8_t debounce_read(GPIO_TypeDef *port, uint16_t pin)
{
    uint8_t s1 = (HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_SET) ? 1 : 0; /**
    first read the state1 */
    HAL_Delay(20);     // Wait for mechanical contacts to settle
    uint8_t s2 = (HAL_GPIO_ReadPin(port, pin) == GPIO_PIN_SET) ? 1 : 0; // 2nd reading,
    if (s1 == s2) // if they both match return that state
        return s1;
    return 1; // if unstable we can treat as released.
}
