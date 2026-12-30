#include "stm32f1xx_hal.h"
#include "board.h"

void SysTick_Handler(void) { HAL_IncTick(); }

int main(void) {
    HAL_Init();
    
    gpio_config();

    uint32_t start = 0, last_alarm = 0, alarm_sound = 0;
    uint8_t counting = 0, alarm = 0;

    while (1) {
        if (switch_isPressed()) {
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
          alarm_output(alarm_sound);
          
        }
        else{
          alarm_sound = 0;
          alarm_output(alarm_sound);
        }
    }
}