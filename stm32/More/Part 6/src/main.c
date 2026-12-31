/**
 * added the comments for better understanding incase anyone looking into this */

#include "stm32f1xx_hal.h"
#include "debounce.h"

void SysTick_Handler(void)
{
    HAL_IncTick();
}

static void GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();                           // enables GPIOAs peripheral clock.
    __HAL_RCC_GPIOC_CLK_ENABLE();                           // it enables GPIOCs peripheral clock
    GPIO_InitTypeDef GPIO_InitStruct = {0};                 // GPIO_InitTypeDef is a HAL structure containing the configuration parameters for a GPIO pin or group of pins
    GPIO_InitStruct.Pin = GPIO_PIN_0;                       // Were configuring pin 0 of GPIOA.
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;                 // here what we want is PA0 to receive a signal.. not drive an output voltage.
    GPIO_InitStruct.Pull = GPIO_PULLUP;                     // this. establishes a HIGH default state while the button is released.
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);                 // this is where the configuration is actually applied to GPIOAs hardware registers.
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);    // sets the PC13 HIGH.. keeping the LED initially OFF.
    
    GPIO_InitStruct.Pin = GPIO_PIN_13;                      // 
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;             // 	configures the pin as a general purpose push--pull output.
    GPIO_InitStruct.Pull = GPIO_NOPULL;                     // 	Doesnt use an internal pullup or pulldown...
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;            // 	Selects the low GPIO output speed setting..
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

int main(void)
{
    HAL_Init();
    GPIO_Init();
    /*
    while (1){
        GPIO_PinState button_state;                                                                 // this stores the current digital state of the button "can be: (SET/HIGH or RESET/LOW)."
        button_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);                                         // reads the physical logic level of PA0 and stores the result in button_state.
        if (button_state == GPIO_PIN_RESET) HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);  // LOW
        else HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);                                   // HIGH
    }
      */  
     /* method 1 */
    while(1){
        if (debounce_read(GPIOA, GPIO_PIN_0) == 0) // button pressed (LOW)
            GPIOC->BSRR = (1U<<29); // turn the led on
        else    // button released (HIGH) or unstable
            GPIOC->BSRR = (1U<<13); // turn the led off
    }
    /* method 2 */
    while(1){
        if(button_is_pressed())
            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); // itll run once per mechanical click. no delay needed
    }

    return 0;
}