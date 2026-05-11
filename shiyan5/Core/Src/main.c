#include "main.h"
#include "tim.h"
#include "gpio.h"

uint16_t pwmVal = 0;  // PWM?????
#define BREATH_TIME 4000
#define MAX_PWM 999  // ??PWM?(ARR?)

void SystemClock_Config(void);

int main(void) {
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();  // ???GPIO
    MX_TIM2_Init();  // ???TIM2(PWM??)

    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);  // ??TIM2?PWM??

    while (1) {
        // ????(3???0?MAX_PWM)
        for (pwmVal = 0; pwmVal < MAX_PWM; pwmVal++) {
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pwmVal);  // ??PWM???
            HAL_Delay(BREATH_TIME / (MAX_PWM * 2));  // ??,???????3????
        }

        // ????(3???MAX_PWM?0)
        for (pwmVal = MAX_PWM; pwmVal > 0; pwmVal--) {
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pwmVal);  // ??PWM???
            HAL_Delay(BREATH_TIME / (MAX_PWM * 2));  // ??,???????3????
        }

        HAL_Delay(200);  // ????,?????????,200ms??
    }
}

void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    // ?????
    if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK) {
        Error_Handler();
    }

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 2;  // HSE????
    RCC_OscInitStruct.PLL.PLLN = 20; // PLL??
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
    RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
    RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV4;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
        | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK) {
        Error_Handler();
    }
}

void Error_Handler(void) {
    // ????
    __disable_irq();
    while (1) {
        // ??????????
    }
}
