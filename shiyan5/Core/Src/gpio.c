#include "gpio.h"

void MX_GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();  // ??GPIOA??

    // ??PA0?PWM????
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_0;  // PA0??
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;  // ??????
    GPIO_InitStruct.Pull = GPIO_NOPULL;  // ???????
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;  // ??
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);  // ???PA0
}
