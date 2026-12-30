#pragma once

#include <stdint.h>
#include "config.h"
#include "stm32f1xx.h"

void gpio_config(void);
uint8_t switch_isPressed(void);
void alarm_output(uint8_t on);