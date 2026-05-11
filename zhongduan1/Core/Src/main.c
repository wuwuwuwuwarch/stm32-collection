#include "main.h"
#include "gpio.h"

typedef enum {
    LED_MODE_OFF = 0, 
    LED_MODE_ON        
} LED_Mode;

LED_Mode current_mode = LED_MODE_OFF;
uint8_t key1_pressed = 0;
uint8_t key2_pressed = 0;
short flag = 0;


void do1(void);
void do2(void);

int main(void)
{
    HAL_Init();
    MX_GPIO_Init();

    uint32_t delay_time = 0;

    while (1)
    {
        delay_time++;

        if (key1_pressed) {
            current_mode = LED_MODE_ON;
            key1_pressed = 0;
        }

        if (key2_pressed) {
            current_mode = LED_MODE_OFF;
            key2_pressed = 0;
        }

        if (current_mode == LED_MODE_ON) {
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
        } else {
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
        }

        do2();
        while (flag == 0);
        do1();

        if (delay_time > 10000) {
            delay_time = 0;
        }
    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_2) {
        flag = 1;
    } else if (GPIO_Pin == GPIO_PIN_3) {
        flag = 0;
    }
}

void do1(void) {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);  // ?? LED
}

void do2(void) {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); // ?? LED
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }
}
void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
