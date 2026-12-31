#include "debounce.h"

/* itll be method 1 */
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

/* method 2 here we go */
uint8_t button_is_pressed(void)
{
    static uint8_t last_state = 1; // not pressed-> pull-up
    static uint32_t last_change = 0;
    static uint8_t stable_state = 1;

    uint8_t current_s = (GPIOA->IDR & (1U << 0)) ? 1:0; 
    uint32_t now_s = HAL_GetTick();

    if(current_s != last_state){
        last_state = current_s;
        last_change = now_s;    // here we gonna start the debounce  timer
        return 0;
    }
    /* if its stable for 20ms */
    if((now_s - last_change) >= 20 && current_s != stable_state){
        stable_state = current_s;
        if(current_s == 0)  // transitioned to be pressed
            return 1;       // we detect an edge
    }
    return 0;
}