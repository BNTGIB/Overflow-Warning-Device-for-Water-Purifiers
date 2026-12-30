#include "stm32f1xx_hal.h"
// Bắt buộc, thiếu thì HAL_Delay/HAL_GetTick không chạy
void SysTick_Handler(void) { HAL_IncTick(); }

static void gpio_config(void){
    RCC->APB2ENR |= (1U << 3);

    GPIOB->CRL &= ~(0xFU << 0);// N0 - switch
    GPIOB->CRL |= (0x8U << 0);
    GPIOB->ODR |= (1U << 0);

    GPIOB->CRL &= ~(0xFU << 4);// LED đỏ
    GPIOB->CRL |= (0x2U << 4);
  
    GPIOB->CRH &= ~(0xFU << 8);// còi
    GPIOB->CRH |= (0x2U << 8);
}
static uint8_t switch_isPressed(void){
    return !(GPIOB->IDR & (1U << 0));
}
static void alarm_output(uint8_t on){
    if(on){
      GPIOB->BSRR = (1U << 1);
      GPIOB->BSRR = (1U << 10);
    }
    else{
      GPIOB->BSRR = (1U << (1+16));
      GPIOB->BSRR = (1U << (10+16));
    }
}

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