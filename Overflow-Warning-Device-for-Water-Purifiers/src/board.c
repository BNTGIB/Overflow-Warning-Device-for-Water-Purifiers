#include "board.h"

void pin_config(uint8_t pin, uint8_t mode ){
    volatile uint32_t *reg = pin < 8 ? &GPIOB->CRL : &GPIOB->CRH;
    uint32_t shift = (pin % 8) * 4;

    *reg = (*reg & ~(0xFu << shift) | (mode << shift));

}

void gpio_config(void){
    RCC->APB2ENR |= (1U << 3);

    pin_config(SWITCH_PIN, 0x8U);
    GPIOB->ODR |= (1U << SWITCH_PIN);
    pin_config(LED_PIN, 0x2U);
    pin_config(BUZZER_PIN, 0x2U);
    
}
uint8_t switch_isPressed(void){
    return !(GPIOB->IDR & (1U << SWITCH_PIN));
}
void alarm_output(uint8_t on){
    if(on)
      GPIOB->BSRR = (1U << LED_PIN | 1U << BUZZER_PIN); 
    else
      GPIOB->BSRR = (1U << (LED_PIN + 16 ) | 1U << (BUZZER_PIN + 16));

}
