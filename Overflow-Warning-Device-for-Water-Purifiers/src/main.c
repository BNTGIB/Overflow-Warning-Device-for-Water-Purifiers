#include "stm32f1xx_hal.h"

// Bắt buộc, thiếu thì HAL_Delay/HAL_GetTick không chạy
void SysTick_Handler(void) { HAL_IncTick(); }

int main(void) {
    HAL_Init();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_0;                 // N0 - switch
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &g);

    g.Pin = GPIO_PIN_1;                 // LED đỏ
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &g);

    g.Pin = GPIO_PIN_10;                 // còi
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &g);

    uint32_t start = 0, last_alarm = 0, alarm_sound = 0;
    uint8_t counting = 0, alarm = 0;

    while (1) {
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_RESET) {
            if (!counting) { counting = 1; start = HAL_GetTick(); }
            if (HAL_GetTick() - start >= 30000) alarm = 1;
        } else {
            counting = 0;
            alarm = 0;
            last_alarm = 0;
        }

        if(alarm){
          if(!last_alarm){
            last_alarm = HAL_GetTick();
            alarm_sound = 1;
          } 

          if(HAL_GetTick() - last_alarm >= 800){
            last_alarm = HAL_GetTick();
            alarm_sound ^= 1;
          }
    
          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, alarm_sound ? GPIO_PIN_SET : GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, alarm_sound ? GPIO_PIN_SET : GPIO_PIN_RESET);

        }
        else{
          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);
        }


    }
}